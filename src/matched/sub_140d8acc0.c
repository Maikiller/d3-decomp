extern void sub_140d70c60(void *, void **);
void sub_140d8acc0(char *p, void *q) {
    void **v = (void **)(p + 8);
    if (*v) sub_140d70c60(q, v);
    *(int *)(p + 4) = *p = *(int *)(p + 0x10) = 0;
}
