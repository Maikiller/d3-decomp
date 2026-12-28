struct Tag {};
typedef struct { char bytes[0x160]; } Item;
typedef struct { Item *data; __int64 size, capacity; } Array;
extern void sub_1401fe410(Item *, Item *, Tag);
extern void sub_140175be0(void *);

extern "C" void sub_1401ff880(Array *a)
{
    Item *start = a->data;
    Item *end = start + a->size;
    sub_1401fe410(start, end, Tag());
    if (a->capacity >= 0) {
        Item *start = a->data;
    Item *end = start + a->size;
    sub_140175be0(a->data);
        a->data = 0;
    }
}
