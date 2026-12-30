extern void sub_140e9bfc0(char *, int, int);
extern void sub_140e9a690(char *);
extern void sub_140e9a480(char *, int);
unsigned char sub_140e9c3e0(char *p) {
    sub_140e9bfc0(p, 0x7f, 7);
    sub_140e9a690(p);
    sub_140e9a480(p, 0xd9);
    ++p[0x34b4];
    return 1;
}
