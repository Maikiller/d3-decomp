extern __int64 *sub_140175b80(__int64 *);
char *sub_140146920(char *p) {
    __int64 t;
    *(__int64 *)p = 0;
    *(int *)(p + 8) = -1;
    *(__int64 *)p = *sub_140175b80(&t);
    return p;
}
