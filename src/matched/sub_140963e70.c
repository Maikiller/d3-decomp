#include <string.h>
extern "C" { void sub_140790f60(void *); void sub_140af70a0(void *); }
static __forceinline bool has(char *p, int bit) { return (*(unsigned *)(p + 0x10) >> bit) & 1; }
struct U { void *f; void Clear() { if (f) sub_140af70a0(this); } };
extern "C" void sub_140963e70(char *p)
{
    if (*(unsigned *)(p + 0x10) & 0x7) {
        *(__int64 *)(p + 0x18) = 0;
        bool b = has(p, 2);
        *(char *)(p + 0x28) = 0;
        if (b) {
            void *c = *(void **)(p + 0x20);
            if (c) sub_140790f60(c);
        }
    }
    memset(p + 0x10, 0, 4);
    ((U *)(p + 0x8))->Clear();
}
