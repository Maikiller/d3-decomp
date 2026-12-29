#include <string.h>
extern "C" { void sub_14064c610(void *); void sub_140af70a0(void *); }
struct S { char *data; __int64 length; };
extern "C" S *g_14180aec8;
struct U { void *f; void Clear() { if (f) sub_140af70a0(this); } };
extern "C" void sub_140f285b0(char *p)
{
    if (*(unsigned *)(p + 0x10) & 0x1) {
        S *s = *(S **)(p + 0x18);
        if (s != g_14180aec8) {
            *s->data = 0;
            s->length = 0;
        }
    }
    sub_14064c610(p + 0x20);
    memset(p + 0x10, 0, 4);
    ((U *)(p + 0x8))->Clear();
}
