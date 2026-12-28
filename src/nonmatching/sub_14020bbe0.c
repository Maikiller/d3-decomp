struct Tag {};
typedef struct { char bytes[0x2f8]; } Item;
typedef struct { Item *data; __int64 size, capacity; } Array;
extern void sub_140209af0(Item *, Item *, Tag);
extern void sub_140175be0(void *);

extern "C" void sub_14020bbe0(Array *a)
{
    Item *start = a->data;
    Item *end = start + a->size;
    sub_140209af0(start, end, Tag());
    if (a->capacity >= 0) {
        Item *start = a->data;
    Item *end = start + a->size;
    sub_140175be0(a->data);
        a->data = 0;
    }
}
