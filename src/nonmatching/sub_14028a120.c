struct Array { char *data; __int64 count; };
extern char * sub_140289fd0(char *, char *, char *);
extern void sub_140289d50(char *, char *, unsigned char);

void sub_14028a120(struct Array *a, unsigned index, void *b, void *c, unsigned char flag)
{
    char *item = a->data + (__int64)index * 0x228;
    char *end = sub_140289fd0(item + 0x228, a->data + a->count * 0x228, item);
    sub_140289d50(end, a->data + a->count * 0x228, flag);
    --a->count;
}
