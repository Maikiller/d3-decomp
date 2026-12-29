extern void sub_14017d3f0(int *,int *,int *);
void sub_1403d9d10(char *p, unsigned i) {
    int *data = *(int **)p;
    unsigned __int64 *n = (unsigned __int64 *)(p + 0x8);
    sub_14017d3f0(data + i + 1, data + *n, data + i);
    --*n;
}
