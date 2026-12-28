#include <stdint.h>
#include <string.h>
int32_t sub_140175c80(const char *a, uint64_t na, uint64_t start, uint64_t n,
                     const char *b, uint64_t nb) {
    uint64_t left = na - start;
    if (n < left) left = n;
    uint64_t shared = nb < left ? nb : left;
    if (shared) {
        int r = memcmp(a + start, b, (size_t)shared);
        if (r) return r;
    }
    return (int32_t)((uint32_t)left - (uint32_t)nb);
}
