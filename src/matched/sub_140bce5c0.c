typedef struct { char *header, *data; unsigned size, capacity; } Array;
extern void sub_140bce670(Array *, unsigned);
extern void sub_140bcc910(char *, unsigned);
void sub_140bce5c0(Array *p, unsigned n)
{
    if (n >= p->size) {
        if (n > p->capacity)
            sub_140bce670(p, n);
        sub_140bcc910(p->data + 24ull * p->size, n - p->size);
    }
    p->size = n;
}
