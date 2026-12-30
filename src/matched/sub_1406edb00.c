#define P(p,n) (*(char * *)((char *)(p) + (n)))
extern void sub_1404f1050(char *), sub_1401756f0(char *,int);
void sub_1406edb00(char * p) {
    if (P(p,0x7a8)) {
        sub_1404f1050(P(p,0x7a8));
        sub_1401756f0(P(p,0x7a8),0);
        P(p,0x7a8) = 0;
    }
}
