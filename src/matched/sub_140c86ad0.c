typedef int (*GetFlags)(void *, unsigned *);
int sub_140c86ad0(char *p, int *out) {
    unsigned flags;
    int err = (*(GetFlags *)(*(char **)p + 0x98))(p, &flags);
    if (err) return err;
    if (!(flags & 0x10)) return 0x28;
    if (!out) return 0x1f;
    *out = *(int *)(p + 0xec);
    return 0;
}
