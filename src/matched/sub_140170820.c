#define I(p,n) (*(int *)((char *)(p) + (n)))
#define P(p,n) (*(char * *)((char *)(p) + (n)))
extern int sub_140170720(char *);
extern void sub_140170860(int,char *,int), sub_1401709a0(char *,int);
void sub_140170820(char * p) {
    int n = sub_140170720(p);
    sub_140170860(n,P(p,0x28),I(p,0x78)+I(p,0x7c));
    sub_1401709a0(p,n);
}
