typedef struct { char data[0x610]; } Item;
typedef struct { Item *data; __int64 size; } Array;
struct Tag {};
extern void *sub_140479e20(Item *, Item *, Item *);
extern void sub_140479320(void *, Item *, Tag);

void sub_140479f70(Array *a, unsigned index)
{
    Item *dst = a->data + index;
    void *end = sub_140479e20(dst + 1, a->data + a->size, dst);
    sub_140479320(end, a->data + a->size, Tag());
    --a->size;
}
