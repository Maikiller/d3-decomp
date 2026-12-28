extern char *g_1416f5250;
extern void *sub_140113ee0(void), *sub_1401757a0(int,int,void *,int), *sub_1404dabf0(const char *,void *,int);
void sub_1404db390(void) {
    char *p = g_1416f5250;
    *(void * *)(p + 0xb58) = sub_1401757a0(8,4,sub_140113ee0(),1);
    *(void **)*(void * *)(p + 0xb58) = sub_1404dabf0("Shake",sub_140113ee0(),0x20);
}
