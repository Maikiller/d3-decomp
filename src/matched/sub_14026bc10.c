struct Array { char *data; __int64 count, capacity; };
extern void sub_14026adf0(char *, char *, unsigned char);
extern void sub_140175be0(void *);

void sub_14026bc10(struct Array *a, unsigned char flag)
{
    sub_14026adf0(a->data, a->data + a->count * 0x238, flag);
    if (a->capacity >= 0)
        sub_140175be0(a->data);
    a->data = 0;
}
