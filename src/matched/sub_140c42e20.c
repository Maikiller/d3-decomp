extern unsigned char sub_140c429e0(void *);
_Bool sub_140c42e20(char *p, int index) {
    return (p ? sub_140c429e0(((void **)(p + 0x1d8))[index]) : 0) != 0;
}
