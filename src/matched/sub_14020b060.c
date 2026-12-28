typedef struct { char data[128]; } Item;
typedef struct { Item *data; __int64 size; } Array;
extern void sub_14020ab30(Item *, Item *, void *);

void sub_14020b060(Array *a, void *dest)
{
    sub_14020ab30(a->data, a->data + a->size, dest);
}
