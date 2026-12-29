extern unsigned sub_1406e7e40(void *);
extern unsigned sub_140116070(void *, int, unsigned);

unsigned sub_1406e7ea0(char *p) {
    unsigned value = sub_1406e7e40(p);
    value = sub_140116070(p + 4, 4, value);
    return sub_140116070(p + 8, 4, value);
}
