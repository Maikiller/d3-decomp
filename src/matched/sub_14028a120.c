typedef struct { char data[0x228]; } Item;
typedef struct { Item *data; __int64 size; } Array;
struct Tag {};
extern void *sub_140289fd0(Item *, Item *, Item *);
extern void sub_140289d50(void *, Item *, Tag);

void sub_14028a120(Array *a, unsigned index)
{
    Item *dst = a->data + index;
    void *end = sub_140289fd0(dst + 1, a->data + a->size, dst);
    sub_140289d50(end, a->data + a->size, Tag());
    --a->size;
}
