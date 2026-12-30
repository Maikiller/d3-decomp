#define I(p,n) (*(int *)((char *)(p) + (n)))
#define P(p,n) (*(char * *)((char *)(p) + (n)))
#define Q(p,n) (*(__int64 *)((char *)(p) + (n)))
#define B(p,n) (*(char *)((char *)(p) + (n)))
extern void sub_140721b00(char *);
extern char * g_14180aec8;
#include <string.h>
void sub_140aa31d0(char * p) {
    sub_140721b00(p);
    I(p,0x34) = 0;
    P(p,0x38) = g_14180aec8;
    P(p,0x40) = 0;
    *(short *)(p+0x48) = 0;
    B(p,0x4a) = 0;
    Q(p,0x4c) = 0;
    I(p,0x54) = 0;
    memset(p+0x30,0,4);
}
