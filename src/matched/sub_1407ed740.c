extern char *sub_1407ed690(void *,void *);
extern void sub_140502ad0(void *,void *);
unsigned char sub_1407ed740(void *p, void *key, void *out) {
    char *v = sub_1407ed690(p, key);
    if (!v) return 0;
    sub_140502ad0(out, v + 0x60);
    return 1;
}
