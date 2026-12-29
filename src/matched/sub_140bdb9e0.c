void sub_140bdba30(void *, int);

char *sub_140bdb9e0(char *p, void *owner, int n, int flags) {
    *(void **)p = owner;
    *(void **)(p + 0x8) = 0;
    *(void **)(p + 0x10) = 0;
    *(int *)(p + 0x18) = flags;
    if (n)
        sub_140bdba30(p, n);
    return p;
}
