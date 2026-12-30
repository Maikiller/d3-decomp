extern int sub_140ca3ae0(char *, int);
int sub_140ca3e30(char *p, int n) {
    int size = *(int *)(p + 0xc) < 0 ? -*(int *)(p + 0xc) : *(int *)(p + 0xc);
    if (n > size) {
        int error = sub_140ca3ae0(p, n);
        if (error) return error;
    }
    *(int *)(p + 0x8) = n;
    return 0;
}
