typedef void *(*Alloc)(void *, size_t, size_t);
void *sub_140c0cc80(void *, void *);
void *sub_140bf6820(void *p, void *q) {
    void *mem = (*(Alloc **)p)[4](p, 8, 8);
    if (!mem) return 0;
    return sub_140c0cc80(mem, q);
}
