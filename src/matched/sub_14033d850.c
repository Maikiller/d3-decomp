#define P(p,n) (*(char * *)((char *)(p) + (n)))
extern char * sub_1401ba3b0(void), *sub_14036fb10(void);
extern void sub_1402a7d70(char *), sub_14048f7e0(void), sub_14031edf0(int);
extern int sub_140525c40(char *);
void sub_14033d850(void) {
    sub_1402a7d70(sub_1401ba3b0());
    if (sub_140525c40(P(P(sub_14036fb10(),0x20),0x20))) sub_14048f7e0();
    else sub_14031edf0(0);
}
