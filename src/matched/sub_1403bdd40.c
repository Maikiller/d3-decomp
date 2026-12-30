#define I(p,n) (*(int *)((char *)(p) + (n)))
extern char * sub_1401c4cc0(void);
extern int sub_1401c18b0(char *);
extern void sub_1403abe50(char *,int,int);
void sub_1403bdd40(char * p) {
    char * ctx = sub_1401c4cc0();
    if (ctx) {
        int value = sub_1401c18b0(ctx);
        if (I(p,0x170) != value) sub_1403abe50(p,value,0);
    }
}
