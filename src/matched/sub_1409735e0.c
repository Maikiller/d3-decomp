#include <string.h>
extern "C" { void sub_140749be0(void *); void sub_140523580(void *); void sub_140af70a0(void *); }
struct U { void *f; void Clear() { if (f) sub_140af70a0(this); } };
extern "C" void sub_1409735e0(char *self)
{
    if (*(int *)(self + 0x10) & 0x5) {
        if (*(int *)(self + 0x10) & 0x1) {
            void *p = *(void **)(self + 0x18);
            if (p) sub_140749be0(p);
        }
        *(int *)(self + 0x50) = 0;
    }
    sub_140523580(self + 0x20);
    sub_140523580(self + 0x38);
    memset(self + 0x10, 0, 4);
    ((U *)(self + 0x8))->Clear();
}
