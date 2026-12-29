extern char g_141643330[];
extern void ***sub_1401983c0(char *);
extern void sub_14028f900(int);
void sub_1402901b0(int index) {
    void ***p = sub_1401983c0(g_141643330 + (__int64)index * 0x3f30);
    ((void (*)(void *, int))(*p)[9])(p, 0);
    sub_14028f900(index);
}
