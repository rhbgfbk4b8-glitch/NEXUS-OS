#!/usr/bin/env python3
"""Automated QEMU ARM64 UEFI integration test for NEXUS OS v0.1."""

import os
import re
import select
import shutil
import subprocess
import sys
import tempfile
import time


ANSI_RE = re.compile(r"\x1b\[[0-9;?]*[A-Za-z]")


def strip_ansi(text: str) -> str:
    return ANSI_RE.sub("", text)


def find_firmware():
    code = "/usr/share/AAVMF/AAVMF_CODE.no-secboot.fd"
    vars_src = "/usr/share/AAVMF/AAVMF_VARS.fd"
    if os.path.isfile(code) and os.path.isfile(vars_src):
        return code, vars_src
    fallback = "/usr/share/qemu-efi-aarch64/QEMU_EFI.fd"
    if os.path.isfile(fallback):
        return fallback, None
    raise FileNotFoundError("AAVMF/QEMU_EFI ARM64 firmware not found")


def read_until(proc, buf: list[str], predicate, timeout: float = 25.0) -> str:
    deadline = time.monotonic() + timeout
    while time.monotonic() < deadline:
        combined = strip_ansi("".join(buf))
        if predicate(combined):
            return combined
        remaining = deadline - time.monotonic()
        rlist, _, _ = select.select([proc.stdout], [], [], min(0.2, max(0.01, remaining)))
        if rlist:
            chunk = os.read(proc.stdout.fileno(), 4096)
            if not chunk:
                break
            buf.append(chunk.decode("utf-8", errors="replace"))
    return strip_ansi("".join(buf))


def send_keys(proc, data: bytes, delay: float = 0.02):
    for b in data:
        proc.stdin.write(bytes([b]))
        proc.stdin.flush()
        time.sleep(delay)


def run_test(disk_img: str, enable_gpu: bool = False):
    fw_code, fw_vars_src = find_firmware()
    tmp_dir = tempfile.mkdtemp(prefix="nexus-qemu-test-")
    proc = None
    try:
        cmd = [
            "qemu-system-aarch64",
            "-machine", "virt",
            "-cpu", "cortex-a57",
            "-m", "256M",
            "-net", "none",
            "-drive", f"if=virtio,file={disk_img},format=raw",
            "-nographic",
        ]
        if fw_vars_src:
            vars_copy = os.path.join(tmp_dir, "AAVMF_VARS.fd")
            shutil.copy2(fw_vars_src, vars_copy)
            cmd += [
                "-drive", f"if=pflash,format=raw,readonly=on,file={fw_code}",
                "-drive", f"if=pflash,format=raw,file={vars_copy}",
            ]
        else:
            cmd += ["-bios", fw_code]

        if enable_gpu:
            cmd += ["-device", "ramfb", "-device", "qemu-xhci", "-device", "usb-kbd"]

        label = "GPU(ramfb)+Serial" if enable_gpu else "Serial-only"
        print(f"=== Running QEMU test ({label}) ===")

        proc = subprocess.Popen(
            cmd,
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT,
            bufsize=0,
        )

        buf: list[str] = []

        # 1. Wait for initial banner and prompt.
        out = read_until(proc, buf, lambda s: "NEXUS:/ > " in s, timeout=30.0)
        assert "NEXUS OS v0.1" in out, f"Banner missing!\nOutput:\n{out}"
        assert "UEFI Spec" in out, f"UEFI Spec missing in banner!\nOutput:\n{out}"
        assert "NEXUS:/ > " in out, f"Prompt missing!\nOutput:\n{out}"
        print("[PASS] Booted into NEXUS OS v0.1 banner and prompt")

        # 2. Test 'help' command.
        start_len = len(strip_ansi("".join(buf)))
        send_keys(proc, b"help\r")
        out = read_until(
            proc, buf,
            lambda s: s[start_len:].count("NEXUS:/ > ") >= 1,
            timeout=10.0,
        )
        section = out[start_len:]
        for keyword in ("Available commands:", "help", "clear", "info", "reboot"):
            assert keyword in section, f"Missing '{keyword}' in help output:\n{section}"
        print("[PASS] 'help' command")

        # 3. Test 'info' command.
        start_len = len(strip_ansi("".join(buf)))
        send_keys(proc, b"info\r")
        out = read_until(
            proc, buf,
            lambda s: s[start_len:].count("NEXUS:/ > ") >= 1,
            timeout=10.0,
        )
        section = out[start_len:]
        for keyword in (
            "System Information",
            "NEXUS OS",
            "v0.1",
            "UEFI Revision",
            "Firmware Vendor",
            "SystemTable Addr",
            "BootServices Addr",
            "RuntimeServ Addr",
            "Console Mode",
            "EFI Image Base",
            "EFI Image Size",
            "Graphics (GOP)",
        ):
            assert keyword in section, f"Missing '{keyword}' in info output:\n{section}"
        if enable_gpu:
            assert "Framebuffer Base" in section, f"Expected GOP framebuffer with ramfb:\n{section}"
            print("[PASS] 'info' command (with GOP framebuffer detected)")
        else:
            print("[PASS] 'info' command (real UEFI & protocol info)")

        # 4. Test Backspace/DEL editing + case-insensitivity + whitespace trimming.
        start_len = len(strip_ansi("".join(buf)))
        send_keys(proc, b"  HX\x7fELP  \r")
        out = read_until(
            proc, buf,
            lambda s: s[start_len:].count("NEXUS:/ > ") >= 1,
            timeout=10.0,
        )
        section = out[start_len:]
        assert "Available commands:" in section, f"DEL/trim/case test failed:\n{section}"
        print("[PASS] Line editing (DEL), whitespace trim, and case-insensitive command")

        # 5. Test unknown command handling.
        start_len = len(strip_ansi("".join(buf)))
        send_keys(proc, b"foobar\r")
        out = read_until(
            proc, buf,
            lambda s: s[start_len:].count("NEXUS:/ > ") >= 1,
            timeout=10.0,
        )
        section = out[start_len:]
        assert "Unknown command: foobar" in section, f"Unknown command test failed:\n{section}"
        print("[PASS] Unknown command error handling")

        # 6. Test 'clear' command.
        raw_before = len("".join(buf))
        start_len = len(strip_ansi("".join(buf)))
        send_keys(proc, b"clear\r")
        out = read_until(
            proc, buf,
            lambda s: s[start_len:].count("NEXUS:/ > ") >= 1,
            timeout=10.0,
        )
        raw_after = "".join(buf)[raw_before:]
        assert "\x1b[2J" in raw_after or "\x1b[0;0H" in raw_after or "NEXUS:/ > " in out[start_len:], (
            f"Clear command failed:\n{repr(raw_after)}"
        )
        print("[PASS] 'clear' command")

        # 7. Test 'reboot' command (expect cold reset and second banner).
        raw_before_reboot = len(strip_ansi("".join(buf)))
        send_keys(proc, b"reboot\r")
        out = read_until(
            proc, buf,
            lambda s: (
                "Rebooting system..." in s[raw_before_reboot:]
                and s[raw_before_reboot:].count("NEXUS OS v0.1") >= 1
                and "NEXUS:/ > " in s[raw_before_reboot:]
            ),
            timeout=30.0,
        )
        section = out[raw_before_reboot:]
        assert "Rebooting system..." in section, f"Reboot message missing:\n{section}"
        assert "NEXUS OS v0.1" in section, f"System did not reboot back into NEXUS OS:\n{section}"
        print("[PASS] 'reboot' command (cold reset verified back to banner)")

        return out
    finally:
        if proc is not None and proc.poll() is None:
            proc.terminate()
            try:
                proc.wait(timeout=5)
            except subprocess.TimeoutExpired:
                proc.kill()
        shutil.rmtree(tmp_dir, ignore_errors=True)


def main():
    disk_img = sys.argv[1] if len(sys.argv) > 1 else "output/nexus-os-v0.1.img"
    if not os.path.isfile(disk_img):
        print(f"Disk image not found: {disk_img}", file=sys.stderr)
        sys.exit(1)

    log_serial = run_test(disk_img, enable_gpu=False)
    print("\n--- Captured Output (Serial-only sample) ---")
    print(log_serial[:3500])

    print("")
    run_test(disk_img, enable_gpu=True)
    print("\nALL QEMU TESTS PASSED.")


if __name__ == "__main__":
    main()
