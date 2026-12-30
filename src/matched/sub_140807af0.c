#define I(p,n) (*(int *)((char *)(p) + (n)))
#define P(p,n) (*(char * *)((char *)(p) + (n)))
extern void sub_140721b00(char *);
extern char * g_14180aec8;
#include <string.h>
void sub_140807af0(char * p) {
    sub_140721b00(p);
    I(p,0x14) = 0;
    P(p,0x18) = 0;
    P(p,0x20) = 0;
    I(p,0x30) = 0;
    P(p,0x28) = 0;
    P(p,0x38) = g_14180aec8;
    I(p,0x34) = 0;
    memset(p+0x10,0,4);
}
