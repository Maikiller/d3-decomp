extern void *g_1411791f8[];
void sub_140bc5a60(void *);
void *sub_140bc5350(void **p) {
    sub_140bc5a60(p);
    *p = g_1411791f8;
    *(void **)((char *)p + 0x10) = 0;
    return p;
}
