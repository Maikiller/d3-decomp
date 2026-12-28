struct Array { void *header; char *data; __int64 count, capacity; };
extern void sub_140264570(char *, char *, unsigned char);
extern void sub_140175be0(char *);

void sub_140264d50(struct Array *a, unsigned char flag)
{
    sub_140264570(a->data, a->data + a->count * 8, flag);
    if (a->capacity >= 0)
        sub_140175be0(a->data);
    a->data = 0;
}
