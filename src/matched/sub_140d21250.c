int sub_140d29080(void *);
int sub_140d21250(char *p) {
    int r = sub_140d29080(p);
    if (r) return r;
    {
        char *q = *(char **)(p + 0x2b8);
        if (q) **(int **)(q + 0x288) = *(int *)(p + 0x38);
        return 0;
    }
}
