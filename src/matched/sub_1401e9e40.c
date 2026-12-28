typedef struct { char data[0x218]; } Item;
typedef struct { Item *data; __int64 size; } Array;
extern void *sub_140193150(Item *, Item *, Item *);

void sub_1401e9e40(Array *a, unsigned index)
{
    Item *dst = a->data + index;
    sub_140193150(dst + 1, a->data + a->size, dst);
    --a->size;
}
