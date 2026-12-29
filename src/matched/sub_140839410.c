extern "C" {
void *sub_140773c40(int);
void *sub_14083a280(void *, void *, void *);
void *sub_140839410(char *p, void *src) {
    void *o = sub_140773c40(*(int *)(p + 0x4));
    return sub_14083a280(o, p, src);
}
}
