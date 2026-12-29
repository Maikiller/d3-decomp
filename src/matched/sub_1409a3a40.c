extern "C" void sub_140721b00(void *);
extern "C" void *g_14180aec8;
#include <string.h>
struct M {
    char base[0x10];
    int has;
    int cached;
    void *a, *b;
    char pad[0x18];
    void *c, *d;
};
extern "C" void sub_1409a3a40(M *p) {
    sub_140721b00(p);
    p->cached = 0;
    p->a = 0;
    p->b = g_14180aec8;
    p->c = 0;
    p->d = 0;
    memset(&p->has, 0, 4);
}
