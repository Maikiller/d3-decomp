void * sub_1407391e0(void *, void **);
unsigned sub_14076c4e0(int, int);
int sub_140841de0(void *p) {
    void *tmp;
    void *q = sub_1407391e0(p, &tmp);
    return sub_14076c4e0(*(int *)((char *)q + 0x4), -1) <= 0x1b;
}
