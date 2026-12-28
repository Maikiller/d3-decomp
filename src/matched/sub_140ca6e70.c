#include <stdint.h>

/* Valid NUL-terminated string. Result is the low 32 bits of its length. */
int32_t sub_140ca6e70(const char *s) {
    const char *p = s;
    while (*p != 0) ++p;
    return (int32_t)(uint32_t)(p - s);
}
