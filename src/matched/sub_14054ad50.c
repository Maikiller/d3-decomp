typedef struct { char data[0x2f8]; } Item;
typedef struct { Item *data; __int64 size; } Array;
struct Tag {};
extern void *sub_14054acc0(Item *, Item *, Item *);
extern void sub_140209b50(void *, Item *, Tag);

void sub_14054ad50(Array *a, unsigned index)
{
    Item *dst = a->data + index;
    void *end = sub_14054acc0(dst + 1, a->data + a->size, dst);
    sub_140209b50(end, a->data + a->size, Tag());
    --a->size;
}
