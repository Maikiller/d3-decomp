extern char g_141064ff0[];
int sub_140429a30(void *, void *, void *);
void sub_14057d4e0(char *p, char *src) {
    *(int *)(p + 0xc) = *(int *)(src + 0x88);
    *(int *)(p + 0x10) = *(int *)src;
    *(int *)(p + 0x14) = sub_140429a30(src, g_141064ff0, src);
}
