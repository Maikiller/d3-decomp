void sub_140b84b00(void *, void *);
char sub_140b841c0(char *p) {
    *(char *)((char *)p + 0x50) = 0xf;
    *(int *)((char *)p + 0x138) = 1;
    sub_140b84b00(p, p + 0xf8);
    return 0;
}
