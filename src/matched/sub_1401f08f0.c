typedef struct { void **items; unsigned __int64 size; } Array;
extern void sub_1401f2a90(Array *, unsigned __int64);

void sub_1401f08f0(Array *a, unsigned __int64 i)
{
    if (i < a->size - 1) a->items[i] = a->items[a->size - 1];
    sub_1401f2a90(a, a->size - 1);
}
