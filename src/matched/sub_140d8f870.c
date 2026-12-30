#define P(p,n) (*(char * *)((char *)(p) + (n)))
extern void sub_140d8f8b0(char *,char *), sub_140d722e0(char *,char *);
int sub_140d8f870(char * p, char * q) {
    char * ctx = P(q,0x30);
    sub_140d8f8b0(p,ctx);
    sub_140d722e0(ctx,P(p,0x8));
    P(p,0x8) = 0;
    P(p,0) = 0;
    return 0;
}
