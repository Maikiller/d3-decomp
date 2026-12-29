extern int sub_140395da0(void *, int);
extern void sub_1403961c0(void *, int, int);
void sub_140396190(char *p, int x)
{
    int value = sub_140395da0(p, x);
    sub_1403961c0(*(void **)(p + 0x58), value, x);
}
