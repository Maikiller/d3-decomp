#include <string.h>
extern "C" void sub_1407909f0(void *);
extern "C" void sub_140862c60(void *);
extern "C" void sub_140af70a0(void *);
static __forceinline bool has_bit(unsigned h, int i) { return (h >> i) & 1; }
extern "C" void sub_140790b10(char *p) {
    if (*(unsigned *)(p + 0x10) & 0x7) {
        if (*(unsigned char *)(p + 0x10) & 0x1) {
            void *q = *(void **)(p + 0x18);
            if (q) sub_1407909f0(q);
        }
        if (has_bit(*(unsigned *)(p + 0x10), 1)) {
            void *q = *(void **)(p + 0x20);
            if (q) sub_140862c60(q);
        }
        *(int volatile *)(p + 0x28) = 0;
    }
    memset(p + 0x10, 0, 4);
    unsigned __int64 *s = (unsigned __int64 *)(p + 0x8);
    if (*s) sub_140af70a0(s);
}
