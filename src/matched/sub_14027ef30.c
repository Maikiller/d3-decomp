struct Array { char *data; __int64 count, capacity; };
extern void sub_14027ec20(char *, char *, unsigned char);
extern void sub_140175be0(char *);

void sub_14027ef30(struct Array *a, unsigned char flag)
{
    sub_14027ec20(a->data, a->data + a->count * 24, flag);
    if (a->capacity >= 0)
        sub_140175be0(a->data);
    a->data = 0;
}
