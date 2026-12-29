void sub_1402f2180(int), sub_1403727e0(void*), sub_140373f40(void*, int, int, int);
void **sub_14036fb10(void);
void sub_14048d090(void) {
    sub_1402f2180(1);
    void *p = *sub_14036fb10();
    sub_1403727e0(p);
    sub_140373f40(p, 1, 0, 0);
}
