struct Array { char *data; __int64 count, capacity; };
extern void sub_140289d50(char *, char *, unsigned char);
extern void sub_140175be0(void *);

void sub_14028a820(struct Array *a, unsigned char flag)
{
    sub_140289d50(a->data, a->data + a->count * 0x228, flag);
    if (a->capacity >= 0)
        sub_140175be0(a->data);
    a->data = 0;
}
