void *sub_140120360(int,void *);
void sub_140111f40(void *);
void sub_1408c9a00(void *);
void sub_1408c9a10(char *p) {
    if ((p[0x10] & 1) && sub_140120360(0,p+8)) {
        sub_140111f40(*(void **)(p+0x118));
        sub_1408c9a00(p);
    }
}
