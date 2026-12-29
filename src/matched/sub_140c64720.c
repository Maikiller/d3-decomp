int sub_140c64720(char *p, __int64 offset) {
    int *value = (int *)(p + 0x28);
    if (*value < 0) {
        void **obj = *(void ***)(p + 0x8);
        ((void (*)(void *, __int64, int, int *, void *))(*(void ***)obj)[13])(obj, offset, 2, value, 0);
    }
    return *value;
}
