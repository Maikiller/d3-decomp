extern char *sub_1405db520(void);
void sub_140534630(void *, int);
char *sub_140116000(void *);
void sub_1406d48c0(int, void *, int);
void sub_1406cfd60(void *, int);
extern char g_141077790[];
void sub_1406d4ad0(void *a, int b)
{
    if (b == 0) {
        char *p = sub_1405db520();
        if (*(void **)(p + 0x150))
            sub_140534630(*(void **)(p + 0x150), 9);
        sub_140116000(p)[0xa30] = 1;
        sub_1406d48c0(3, g_141077790, 0);
    }
    sub_1406cfd60(a, b);
}
