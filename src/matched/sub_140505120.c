extern void sub_1401fa720(void *self, int idx, void *src);
extern void *sub_1401d5f30(void *src, int id);
extern int sub_1401d5fe0(void *src, int id);
extern void sub_14010fb00(void *d, void *s, int n);
extern void *sub_1401bab30(void *s);

void sub_140505120(char *self, int idx, void *src)
{
    if (idx != -1) {
        sub_1401fa720(self, idx, src);
        sub_14010fb00(self + 0xaa0, sub_1401d5f30(src, 0xc3), 0x200);
        *(void **)(self + 0xca0) = sub_1401bab30(sub_1401d5f30(src, 0xc4));
        *(void **)(self + 0xca8) = sub_1401bab30(sub_1401d5f30(src, 0x65));
        *(int *)(self + 0xcb0) = sub_1401d5fe0(src, 0xc2);
    }
}
