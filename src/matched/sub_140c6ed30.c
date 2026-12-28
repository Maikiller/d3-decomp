void sub_140c6f130(char *);
void sub_140c6ed30(char *p) {
    sub_140c6f130(p);
    sub_140c6f130(p + 0x10);
    *(void **)(p + 0x8) = 0;
    *(void **)(p + 0x20) = 0;
}
