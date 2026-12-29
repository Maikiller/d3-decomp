typedef struct { int *data; unsigned __int64 size; } Array;
void sub_1405062a0(Array *, unsigned);

int *sub_140502200(Array *a, unsigned index)
{
    if (index >= a->size)
        sub_1405062a0(a, index + 1);
    return a->data + index;
}
