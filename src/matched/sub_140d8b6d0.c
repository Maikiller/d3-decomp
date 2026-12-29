extern void sub_140d8f110(void *, int);

int sub_140d8b6d0(unsigned char **p) {
    if (p[3] < p[2]) {
        unsigned char value = *p[3]++;
        return value;
    }
    sub_140d8f110(*p, 0x55);
    return 0;
}
