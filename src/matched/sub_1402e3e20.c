#define I(p,n) (*(int *)((char *)(p) + (n)))
#define P(p,n) (*(char * *)((char *)(p) + (n)))
extern int g_14166ef70;
extern void sub_1402e4eb0(char *,char *), sub_1402e4ba0(char *);
void sub_1402e3e20(char * p, int flag, char * arg) {
    char * q = P(p,0);
    if (I(p,0x8) == g_14166ef70) {
        --I(q,0x30);
        if (!flag) sub_1402e4eb0(q,arg);
        sub_1402e4ba0(q);
    }
}
