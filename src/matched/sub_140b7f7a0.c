extern void sub_140c158e0(void *);
extern void *sub_140b7f910(void *, int);

void *sub_140b7f7a0(char *p) {
    *(void **)p = 0;
    *(void **)(p + 8) = 0;
    sub_140c158e0(p + 0x10);
    *(void **)(p + 8) = sub_140b7f910(p, 0x20000);
    return p;
}
