#define I(p,n) (*(int *)((char *)(p) + (n)))
#define P(p,n) (*(char * *)((char *)(p) + (n)))
#define B(p,n) (*(char *)((char *)(p) + (n)))
extern void sub_140721b00(char *);
extern char * g_14180aec8;
#include <string.h>
void sub_1407c2750(char * p) {
    sub_140721b00(p);
    I(p,0x14) = 0;
    P(p,0x18) = g_14180aec8;
    P(p,0x20) = g_14180aec8;
    I(p,0x28) = 0;
    B(p,0x2c) = 0;
    memset(p+0x10,0,4);
}
