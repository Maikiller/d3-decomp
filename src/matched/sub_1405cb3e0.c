typedef struct { char data[0x2d0]; } Item;
typedef struct { Item *data; __int64 size; } Array;
struct Tag {};
extern void *sub_1405cb0c0(Item *, Item *, Item *);
extern void sub_1404827e0(void *, Item *, Tag);

void sub_1405cb3e0(Array *a, unsigned index)
{
    Item *dst = a->data + index;
    void *end = sub_1405cb0c0(dst + 1, a->data + a->size, dst);
    sub_1404827e0(end, a->data + a->size, Tag());
    --a->size;
}
