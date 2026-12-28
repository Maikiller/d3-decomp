struct Array { char *data; __int64 count, capacity; };
extern void sub_140268330(char *, char *, unsigned char);
extern void sub_140175be0(char *);

void sub_140268520(struct Array *a, unsigned char flag)
{
    sub_140268330(a->data, a->data + a->count * 40, flag);
    if (a->capacity >= 0)
        sub_140175be0(a->data);
    a->data = 0;
}
