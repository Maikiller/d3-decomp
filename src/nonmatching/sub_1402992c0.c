struct Array { char *data; __int64 count, capacity; };
extern void sub_140298cb0(char *, char *, unsigned char);
extern void sub_140175be0(void *);

void sub_1402992c0(struct Array *a, unsigned char flag)
{
    sub_140298cb0(a->data, a->data + a->count * 0x38, flag);
    if (a->capacity >= 0)
        sub_140175be0(a->data);
    a->data = 0;
}
