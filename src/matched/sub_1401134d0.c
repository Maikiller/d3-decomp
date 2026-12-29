void *sub_140113480(void *);
unsigned char sub_140112980(void *, int);

unsigned char sub_1401134d0(char *p) {
    if (p) {
        void *obj = sub_140113480(p);
        if (obj) return sub_140112980(obj, *(int *)(p + 0x38));
    }
    return 0;
}
