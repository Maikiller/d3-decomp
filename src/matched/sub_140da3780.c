void sub_140d722e0(void *, void *);
void sub_140da3780(void **p, void *q) {
    sub_140d722e0(q, *(void **)((char *)p + 0x8));
    *(void **)((char *)p + 0x8) = 0;
    *p = 0;
    *(int *)((char *)p + 0x10) = 0;
}
