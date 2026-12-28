extern void sub_1401ec0f0(void *a, void *b, void *c);
extern int sub_1401d5fe0(void *c, int id);
#define I(o) (*(int *)(a + (o)))

void sub_140267760(char *a, void *b, void *c)
{
    int x, y;
    sub_1401ec0f0(a, b, c);
    I(0x9f8) = sub_1401d5fe0(c, 0xa7);
    I(0x9fc) = sub_1401d5fe0(c, 0xa8);
    x = sub_1401d5fe0(c, 0xa9);
    y = sub_1401d5fe0(c, 0xaa);
    *(float *)(a + 0xa00) = (float)x;
    *(float *)(a + 0xa04) = (float)y;
    if (I(0x9f8))
        I(0x9fc) = 1;
}
