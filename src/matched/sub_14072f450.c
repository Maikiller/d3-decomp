#define I(p,n) (*(int *)((char *)(p) + (n)))
#define P(p,n) (*(char * *)((char *)(p) + (n)))
extern char * sub_14072f840(void);
extern int sub_14072e260(int), sub_1406deb80(int,char *);
int sub_14072f450(void) {
    char * p = sub_14072f840();
    char * q = P(P(p,0x8),0);
    if (!*q) return -1;
    int id = sub_14072e260(I(p,0x4));
    return sub_1406deb80(id,q);
}
