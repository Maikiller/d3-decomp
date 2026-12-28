typedef struct { char data[0x2d0]; } Item;
typedef struct { Item *data; __int64 size; } Array;
struct Tag {};
extern void *sub_1402f5690(Item *, Item *, Item *);
extern void sub_140209bb0(void *, Item *, Tag);

void sub_1402f5850(Array *a, unsigned index)
{
    Item *dst = a->data + index;
    void *end = sub_1402f5690(dst + 1, a->data + a->size, dst);
    sub_140209bb0(end, a->data + a->size, Tag());
    --a->size;
}
