typedef struct { char data[0x160]; } Item;
typedef struct { Item *data; __int64 size; } Array;
struct Tag {};
extern void *sub_14020a9a0(Item *, Item *, Item *);
extern void sub_1401fe410(void *, Item *, Tag);

void sub_14020acd0(Array *a, unsigned index)
{
    Item *dst = a->data + index;
    void *end = sub_14020a9a0(dst + 1, a->data + a->size, dst);
    sub_1401fe410(end, a->data + a->size, Tag());
    --a->size;
}
