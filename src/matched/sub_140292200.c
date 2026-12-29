char *sub_1401ba3b0(void *);
void sub_1401ba4e0(void *, void *, void *);
void sub_140292200(char *p) {
    char *src = sub_1401ba3b0(p);
    if (p != src) sub_1401ba4e0(p, *(void **)src, src + 0x8);
    *(void **)(p + 0x210) = 0;
}
