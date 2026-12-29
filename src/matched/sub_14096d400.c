#include <string.h>
void sub_140721b00(void*);
extern void *g_141808a78, *g_14180aec8;
void sub_14096d400(char *p) {
    sub_140721b00(p);
    *(int*)(p+0x14) = 0;
    *(void**)(p+0x18) = 0;
    *(void**)(p+0x20) = g_141808a78;
    *(void**)(p+0x28) = g_14180aec8;
    memset(p+0x10, 0, 4);
}
