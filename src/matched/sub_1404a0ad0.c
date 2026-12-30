#define I(p,n) (*(int *)((char *)(p) + (n)))
#define P(p,n) (*(char * *)((char *)(p) + (n)))
extern char * sub_14036fb10(void);
extern void sub_1404a1aa0(char *,int);
void sub_1404a0ad0(int flag, int value) {
    char * p = P(sub_14036fb10(),0x20);
    if (!flag) {
        I(p,0x16c) = value;
        sub_1404a1aa0(p+0x388,value);
    }
}
