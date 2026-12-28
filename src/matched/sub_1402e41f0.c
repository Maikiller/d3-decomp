typedef struct { char data[0x178]; } Item;
typedef struct { Item *data; __int64 size; } Array;
struct Tag {};
extern void *sub_1402e3f80(Item *, Item *, Item *);
extern void sub_14029fdd0(void *, Item *, Tag);

void sub_1402e41f0(Array *a, unsigned index)
{
    Item *dst = a->data + index;
    void *end = sub_1402e3f80(dst + 1, a->data + a->size, dst);
    sub_14029fdd0(end, a->data + a->size, Tag());
    --a->size;
}
