#define I(p,n) (*(int *)((char *)(p) + (n)))
extern int sub_1403ded60(void);
extern char * sub_1401ba3b0(void), *g_14167d980;
extern void sub_1403decf0(char *,int), sub_1403deec0(int);
void sub_1403df690(void) {
    if (sub_1403ded60()) sub_1403decf0(sub_1401ba3b0(),1);
    else sub_1403deec0(I(g_14167d980,0x808));
}
