typedef struct { char *header, *data; unsigned size, capacity; } Array;
extern void sub_140b97f00(Array *, unsigned);
extern void sub_140bc8b30(char *, unsigned);
void sub_140bc95c0(Array *p, unsigned n)
{
    if (n >= p->size) {
        if (n > p->capacity)
            sub_140b97f00(p, n);
        sub_140bc8b30(p->data + 24ull * p->size, n - p->size);
    }
    p->size = n;
}
