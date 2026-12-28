struct Array { char *data; __int64 count; };
extern void sub_14024d750(char *, char *);

void sub_14024d7b0(struct Array *a, unsigned index)
{
    sub_14024d750(a->data + 0x120 * ((__int64)index + 1), a->data + 0x120 * a->count);
    --a->count;
}
