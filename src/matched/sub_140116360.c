#define P(p,n) (*(char * *)((char *)(p) + (n)))
struct Owner { virtual void first()=0; virtual void remove(char *)=0; };
extern void sub_1401163a0(char *), sub_1401233b0(int), sub_140175470(char *,int);
int sub_140116360(char * p) {
    sub_1401163a0(P(p,0));
    (*(Owner **)(p+0x8))->remove(p);
    sub_1401233b0(0);
    sub_140175470(p,0x10);
    return 0;
}
