void sub_140c9c850(void *, int, char);
int sub_140cb49c0(char **p) {
    char *q = *p;
    sub_140c9c850(q + 0x218, 0, 1);
    *(int *)((char *)q + 0x294) |= 0x10;
    return 0;
}
