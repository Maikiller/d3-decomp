typedef struct { char data[96]; } Item;
typedef struct { Item *data; __int64 count; } Array;
extern void sub_1402a22e0(Item *, Item *, void *);

void sub_1402a23d0(Array *array, void *arg)
{
    sub_1402a22e0(array->data, array->data + array->count, arg);
}
