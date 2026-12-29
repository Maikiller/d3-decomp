#include <string.h>
extern "C" void sub_140938d00(void *);
extern "C" void sub_140938e70(void *);
extern "C" void sub_140938e50(void *);
extern "C" void sub_140791190(void *);
extern "C" void sub_140af70a0(void *);
struct Msg {
    char *p;
};
static __forceinline bool has(char *p, unsigned mask) { return (*(unsigned *)(p + 0x10) & mask) != 0; }
extern "C" void sub_140938c10(char *p)
{
    if (has(p, 0xf)) {
        if (has(p, 0x1) && *(void **)(p + 0x18))
            sub_140938d00(*(void **)(p + 0x18));
        if (has(p, 0x2) && *(void **)(p + 0x20))
            sub_140938e70(*(void **)(p + 0x20));
        if (has(p, 0x4) && *(void **)(p + 0x28))
            sub_140938e50(*(void **)(p + 0x28));
        if (has(p, 0x8) && *(void **)(p + 0x30))
            sub_140791190(*(void **)(p + 0x30));
    }
    memset(p + 0x10, 0, 4);
    char *u = p + 0x8;
    if (*(void **)u)
        sub_140af70a0(u);
}
