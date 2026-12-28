int a(void*); void b(void*);
int sub_14050da40(unsigned char *p) {
    int r = a(p);
    if ((p[0x18] & 4) && r != ((p[0x18] >> 2) & 1)) b(p);
    return r;
}
