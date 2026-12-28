extern char *g_1416f5250;
extern void *sub_140113ee0(void), *sub_1401757a0(int,int,void *,int), *sub_1404ce190(const char *,void *,int);
void sub_1404ce440(void) {
    char *p = g_1416f5250;
    *(void * *)(p + 0xb68) = sub_1401757a0(8,4,sub_140113ee0(),1);
    *(void **)*(void * *)(p + 0xb68) = sub_1404ce190("CComplexEffect",sub_140113ee0(),0x80);
}
