struct Buffer { int *begin, *end, *capacity; unsigned index; };
extern void sub_140160e90(void *, unsigned);
void f(Buffer *a) {
    sub_140160e90(a, a->index + 1);
    unsigned n = a->index + 1;
    __int64 count = a->end - a->begin;
    sub_140160e90(a, n < count ? count : n);
    a->begin[a->index] = 1;
}
