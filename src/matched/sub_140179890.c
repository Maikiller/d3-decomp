typedef struct { char *data; __int64 count, capacity; } Array;
extern void sub_140178e20(char *, char *, unsigned char);
extern void sub_140175be0(void *);
void sub_140179890(Array *p, unsigned char flag)
{
    sub_140178e20(p->data, p->data + p->count * 40, flag);
    if (p->capacity >= 0) sub_140175be0(p->data);
    p->data = 0;
}
