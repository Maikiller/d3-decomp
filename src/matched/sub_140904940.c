typedef void *(*Method)(void *);
extern char sub_14090cdb0(void *, void *);
unsigned char sub_140904940(Method **p, void *q) {
    void *v = (**p)(p);
    if (v) return sub_14090cdb0(v, q) != 0;
    return 0;
}
