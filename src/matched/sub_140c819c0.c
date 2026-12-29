extern void sub_140d0d740(void *);
int sub_140c819c0(char *p) {
    char *it = p + 0x11aa8;
    __int64 count = 8;
    do {
        sub_140d0d740(it);
        it += 0xc0;
    } while (--count);
    return 0;
}
