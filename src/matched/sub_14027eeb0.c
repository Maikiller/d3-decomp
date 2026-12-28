struct Array { char *data; __int64 count, capacity; };
extern void sub_14027eb70(char *, char *, unsigned char);
extern void sub_140175be0(char *);

void sub_14027eeb0(struct Array *a, unsigned char flag)
{
    sub_14027eb70(a->data, a->data + a->count * 32, flag);
    if (a->capacity >= 0)
        sub_140175be0(a->data);
    a->data = 0;
}
