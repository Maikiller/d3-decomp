void *sub_1407d2320(void*);
void sub_140193bb0(void*, void*);
void sub_1407d2210(char *p, void *q) {
    void *v = *(void**)(p+0x8);
    if (!v) *(void**)(p+0x8) = v = sub_1407d2320(p);
    sub_140193bb0(v, q);
}
