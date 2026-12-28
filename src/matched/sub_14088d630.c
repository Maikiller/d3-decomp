#include <string.h>
extern "C" void sub_14088d5b0(void *);
extern "C" void sub_140af70a0(void *);
static inline bool has_bit(const char *bits, int i) { return (((const unsigned *)bits)[i / 32] & (1u << (i % 32))) != 0; }
void sub_14088d630(char *m) {
    if (*(unsigned *)(m + 0x10) & 0x7) {
        if (has_bit(m + 0x10, 0)) {
            if (*(void **)(m + 0x18)) sub_14088d5b0(*(void **)(m + 0x18));
        }
        if (has_bit(m + 0x10, 1)) {
            if (*(void **)(m + 0x20)) sub_14088d5b0(*(void **)(m + 0x20));
        }
        if (has_bit(m + 0x10, 2)) {
            if (*(void **)(m + 0x28)) sub_14088d5b0(*(void **)(m + 0x28));
        }
    }
    memset(m + 0x10, 0, 4);
    if (*(__int64 *)(m + 0x8)) sub_140af70a0(m + 0x8);
}
