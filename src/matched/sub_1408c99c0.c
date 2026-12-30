#define I(p,n) (*(int *)((char *)(p) + (n)))
#define P(p,n) (*(char * *)((char *)(p) + (n)))
#define B(p,n) (*(char *)((char *)(p) + (n)))
extern void sub_140111f40(char *), sub_140120360(int,char *);
void sub_1408c99c0(char * p) {
    if (B(p,0x10)&1) sub_140111f40(P(p,0x118));
    sub_140120360(0,p+0x8);
    I(p,0x10) &= ~3;
    P(p,0x128) = 0;
}
