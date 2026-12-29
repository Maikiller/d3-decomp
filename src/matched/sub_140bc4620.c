extern char *sub_140b7bef0(char *,void *,int *);
unsigned char sub_140bc4620(char *p, void *k, int *out) {
    char *v = sub_140b7bef0(p + 0x10, k, out);
    if (!v) return 6;
    *out = *(int *)(v + 0x10);
    return 0;
}
