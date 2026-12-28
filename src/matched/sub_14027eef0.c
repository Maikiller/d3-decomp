struct Array { char *data; __int64 count, capacity; };
extern void sub_14027ebc0(char *, char *, unsigned char);
extern void sub_140175be0(char *);

void sub_14027eef0(struct Array *a, unsigned char flag)
{
    sub_14027ebc0(a->data, a->data + a->count * 72, flag);
    if (a->capacity >= 0)
        sub_140175be0(a->data);
    a->data = 0;
}
