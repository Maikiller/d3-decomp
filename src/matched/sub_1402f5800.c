typedef struct { char data[0x2e8]; } Item;
typedef struct { Item *data; __int64 size; } Array;
struct Tag {};
extern void *sub_1402f5620(Item *, Item *, Item *);
extern void sub_140209a30(void *, Item *, Tag);

void sub_1402f5800(Array *a, unsigned index)
{
    Item *dst = a->data + index;
    void *end = sub_1402f5620(dst + 1, a->data + a->size, dst);
    sub_140209a30(end, a->data + a->size, Tag());
    --a->size;
}
