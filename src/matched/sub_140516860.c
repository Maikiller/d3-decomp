typedef unsigned __int64 u64;
struct P { u64 h; char d[1]; };
struct P *sub_1401ba3b0(void);
void sub_1401ba4e0(void *t, u64 h, char *d);
void sub_140517080(void *a);
void sub_1401eacc0(void *a, int b);
void sub_140516860(unsigned char *a, int b)
{
    if (b != ((a[0x18] >> 2) & 1)) {
        if (b == 0) {
            struct P *e;
            if (*(int *)(a + 0xc80))
                sub_140517080(a);
            e = sub_1401ba3b0();
            if ((struct P *)(a + 0xa60) != e)
                sub_1401ba4e0(a + 0xa60, e->h, e->d);
            *(int *)(a + 0xc68) = -1;
        }
        sub_1401eacc0(a, b);
    }
}
