#include <string.h>
extern "C" void sub_1407909f0(void *);
extern "C" void sub_140af70a0(void *);
extern "C" void *g_14180aec8;
static inline bool has(const char *p, int i) { return (*(const unsigned *)(p + 0x10) & (1u << i)) != 0; }
extern "C" void sub_140ef68b0(char *p) {
    if (*(unsigned *)(p + 0x10) & 3) {
        if (has(p, 0)) {
            if (*(void **)(p + 0x18))
                sub_1407909f0(*(void **)(p + 0x18));
        }
        if (has(p, 1)) {
            void **s = *(void ***)(p + 0x20);
            if (s != g_14180aec8) {
                *(char *)*s = 0;
                s[1] = 0;
            }
        }
    }
    memset(p + 0x10, 0, 4);
    if (*(void **)(p + 0x8))
        sub_140af70a0(p + 0x8);
}
