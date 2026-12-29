extern void sub_1406047f0(void *);
extern void sub_1406043f0(void *, void *, unsigned char);

void sub_1406043b0(char *p) {
    sub_1406047f0(p);
    sub_1406043f0(p, p + 0x18, 1);
    sub_1406043f0(p, p + 0x98, 0);
}
