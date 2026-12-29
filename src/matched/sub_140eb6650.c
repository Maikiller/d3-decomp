extern void sub_140eb6490(void *);
char *sub_140eb6650(char *p, unsigned char v) {
    sub_140eb6490(p);
    p[0x8] = v;
    *(int *)p = 1;
    return p;
}
