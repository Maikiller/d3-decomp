typedef struct { char data[0x108]; } Item;
typedef struct { Item *data; __int64 size; } Array;
struct Tag {};
extern void *sub_1402d9780(Item *, Item *, Item *);
extern void sub_1402d89d0(void *, Item *, Tag);

void sub_1402d9920(Array *a, unsigned index)
{
    Item *dst = a->data + index;
    void *end = sub_1402d9780(dst + 1, a->data + a->size, dst);
    sub_1402d89d0(end, a->data + a->size, Tag());
    --a->size;
}
