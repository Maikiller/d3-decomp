typedef struct { char data[0x110]; } Item;
typedef struct { Item *data; __int64 size; } Array;
struct Tag {};
extern void *sub_1402f56f0(Item *, Item *, Item *);
extern void sub_1402f51d0(void *, Item *, Tag);

void sub_1402f58a0(Array *a, unsigned index)
{
    Item *dst = a->data + index;
    void *end = sub_1402f56f0(dst + 1, a->data + a->size, dst);
    sub_1402f51d0(end, a->data + a->size, Tag());
    --a->size;
}
