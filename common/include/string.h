#ifndef NEXUS_STRING_H
#define NEXUS_STRING_H

#include <stddef.h>
#include <stdint.h>

/* Freestanding memory operations (also satisfies compiler-generated calls). */
void *memcpy(void *dst, const void *src, size_t n);
void *memmove(void *dst, const void *src, size_t n);
void *memset(void *dst, int value, size_t n);
int memcmp(const void *a, const void *b, size_t n);

/* UTF-16 (CHAR16) string helpers for UEFI. */
typedef uint16_t nexus_char16_t;

size_t str16_len(const nexus_char16_t *s);
int str16_cmp(const nexus_char16_t *a, const nexus_char16_t *b);
const nexus_char16_t *str16_trim_leading(const nexus_char16_t *s);
void str16_trim_trailing(nexus_char16_t *s);
void str16_to_lower_ascii(nexus_char16_t *s);
nexus_char16_t *str16_copy(nexus_char16_t *dst, const nexus_char16_t *src, size_t max_chars);

#endif /* NEXUS_STRING_H */
