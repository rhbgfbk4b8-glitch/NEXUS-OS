#include "string.h"

void *memcpy(void *dst, const void *src, size_t n) {
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    while (n-- > 0) {
        *d++ = *s++;
    }
    return dst;
}

void *memmove(void *dst, const void *src, size_t n) {
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    if (d == s || n == 0) {
        return dst;
    }
    if (d < s) {
        while (n-- > 0) {
            *d++ = *s++;
        }
    } else {
        d += n;
        s += n;
        while (n-- > 0) {
            *--d = *--s;
        }
    }
    return dst;
}

void *memset(void *dst, int value, size_t n) {
    uint8_t *d = (uint8_t *)dst;
    uint8_t v = (uint8_t)value;
    while (n-- > 0) {
        *d++ = v;
    }
    return dst;
}

int memcmp(const void *a, const void *b, size_t n) {
    const uint8_t *pa = (const uint8_t *)a;
    const uint8_t *pb = (const uint8_t *)b;
    while (n-- > 0) {
        if (*pa != *pb) {
            return (int)*pa - (int)*pb;
        }
        pa++;
        pb++;
    }
    return 0;
}

size_t str16_len(const nexus_char16_t *s) {
    size_t len = 0;
    if (s == NULL) {
        return 0;
    }
    while (s[len] != 0) {
        len++;
    }
    return len;
}

int str16_cmp(const nexus_char16_t *a, const nexus_char16_t *b) {
    if (a == b) {
        return 0;
    }
    if (a == NULL) {
        return -1;
    }
    if (b == NULL) {
        return 1;
    }
    while (*a != 0 && *a == *b) {
        a++;
        b++;
    }
    return (int)*a - (int)*b;
}

static int is_space16(nexus_char16_t c) {
    return (c == L' ' || c == L'\t' || c == L'\r' || c == L'\n');
}

const nexus_char16_t *str16_trim_leading(const nexus_char16_t *s) {
    if (s == NULL) {
        return NULL;
    }
    while (*s != 0 && is_space16(*s)) {
        s++;
    }
    return s;
}

void str16_trim_trailing(nexus_char16_t *s) {
    size_t len;
    if (s == NULL) {
        return;
    }
    len = str16_len(s);
    while (len > 0 && is_space16(s[len - 1])) {
        s[--len] = 0;
    }
}

void str16_to_lower_ascii(nexus_char16_t *s) {
    if (s == NULL) {
        return;
    }
    while (*s != 0) {
        if (*s >= L'A' && *s <= L'Z') {
            *s = (nexus_char16_t)(*s + (L'a' - L'A'));
        }
        s++;
    }
}

nexus_char16_t *str16_copy(nexus_char16_t *dst, const nexus_char16_t *src, size_t max_chars) {
    size_t i = 0;
    if (dst == NULL || max_chars == 0) {
        return dst;
    }
    if (src == NULL) {
        dst[0] = 0;
        return dst;
    }
    while (i + 1 < max_chars && src[i] != 0) {
        dst[i] = src[i];
        i++;
    }
    dst[i] = 0;
    return dst;
}
