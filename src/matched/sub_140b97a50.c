typedef struct { char *header, *data; unsigned size, capacity; } Array;
extern void sub_140b97f00(Array *, unsigned);
extern void sub_140b96310(char *, unsigned);
void sub_140b97a50(Array *p, unsigned n)
{
    if (n >= p->size) {
        if (n > p->capacity)
            sub_140b97f00(p, n);
        sub_140b96310(p->data + 24ull * p->size, n - p->size);
    }
    p->size = n;
}
