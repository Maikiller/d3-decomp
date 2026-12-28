extern void *sub_140197cf0(void *p);
extern int sub_14022a020(void *p);
extern long long *sub_140229690(void *p);
extern void sub_14022a830(void *p, int a, int b, int c);

void sub_140510950(char *self, int a, int b, int c)
{
    void *p = sub_140197cf0(self + 0xf60);
    if (sub_14022a020(self) == 1 && *sub_140229690(p) == *(long long *)(self + 0x30))
        return;
    sub_14022a830(self, a, b, c);
}
