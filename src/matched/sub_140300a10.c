typedef struct { char data[0x5f8]; } Item;
typedef struct { Item *data; __int64 size; } Array;
struct Tag {};
extern void *sub_140300840(Item *, Item *, Item *);
extern void sub_1402ffe90(void *, Item *, Tag);

void sub_140300a10(Array *a, unsigned index)
{
    Item *dst = a->data + index;
    void *end = sub_140300840(dst + 1, a->data + a->size, dst);
    sub_1402ffe90(end, a->data + a->size, Tag());
    --a->size;
}
