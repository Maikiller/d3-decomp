#include <string.h>
inline bool has(const unsigned *flags, int bit) { return (flags[bit / 32] & (1u << (bit % 32))) != 0; }
extern void sub_140790f60(void *);
extern void sub_140790f60(void *);
extern void sub_140af70a0(void *);
void sub_140f18d20(char *p)
{
    unsigned *flags = (unsigned *)(p + 0x10);
    if (*flags & 7) {
        if ((*flags & 1) && *(void **)(p + 0x18))
            sub_140790f60(*(void **)(p + 0x18));
        bool clear = has(flags, 2);
        *(__int64 *)(p + 0x20) = 0;
        if (clear && *(void **)(p + 0x28))
            sub_140790f60(*(void **)(p + 0x28));
    }
    memset(flags, 0, 4);
    if (*(void **)(p + 8)) sub_140af70a0(p + 8);
}
