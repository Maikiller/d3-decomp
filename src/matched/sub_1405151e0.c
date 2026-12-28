extern char *sub_140198140(void *p);
extern void *sub_140197fb0(void *p);
extern int sub_1401f9bc0(void *p);
extern int sub_1401f9bf0(void *p);
extern void sub_140412e30(void *a, int z, int n, int m, int one);
extern void sub_140412f20(void *a, int x, int y);

void sub_1405151e0(char *self)
{
    char *a = sub_140198140(self + 0xa60);
    void *b = sub_140197fb0(self + 0xc68);
    int x = sub_1401f9bc0(a);
    int n = x - sub_1401f9bf0(a);
    sub_140412e30(b, 0, n > 0 ? n : 0, *(int *)(a + 0xc18), 1);
    sub_140412f20(b, 1, 4);
}
