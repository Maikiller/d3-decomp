int sub_140d0c630(void *, void *, int, int, void *);
int sub_140ce2fd0(char *p, void *arg, int type, void *out) {
    return sub_140d0c630(*(void **)(p + 0x8), arg, 1, type, out) != 0;
}
