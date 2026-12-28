void sub_140c1abb0(char *);
void sub_140c1abd0(char *p) {
    sub_140c1abb0(p);
    p[0x38] = 0xff;
    *(void **)(p + 0x18) = 0;
    *(void **)(p + 0x20) = 0;
    *(void **)(p + 0x28) = 0;
    *(void **)(p + 0x30) = 0;
}
