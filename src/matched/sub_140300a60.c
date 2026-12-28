typedef struct { char data[0x320]; } Item;
typedef struct { Item *data; __int64 size; } Array;
struct Tag {};
extern void *sub_140300900(Item *, Item *, Item *);
extern void sub_1402fff00(void *, Item *, Tag);

void sub_140300a60(Array *a, unsigned index)
{
    Item *dst = a->data + index;
    void *end = sub_140300900(dst + 1, a->data + a->size, dst);
    sub_1402fff00(end, a->data + a->size, Tag());
    --a->size;
}
