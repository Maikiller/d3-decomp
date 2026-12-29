extern int sub_140d70180(void *, void *, void *);

int sub_140d702d0(char *p, void *arg, void **out) {
    int result = sub_140d70180(p, arg, out);
    if (!result) {
        *out = *(void **)(p + 0x38);
        *(void **)(p + 0x38) = 0;
        *(void **)(p + 0x40) = 0;
    }
    return result;
}
