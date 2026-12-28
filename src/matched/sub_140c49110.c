extern unsigned char sub_140c490b0(unsigned char);
void sub_140c49110(unsigned char *dst, unsigned char *src, unsigned __int64 n) {
    if (n < 1) return;
    do {
        *dst++ = sub_140c490b0(*src);
        if (!*src++) break;
    } while (--n);
}
