typedef struct { char data[0x2e8]; } Item;
typedef struct { Item *data; __int64 count; } Array;
extern void sub_1402a22d0(Item *, Item *, __int64);

void sub_1402a23b0(Array *array, __int64 arg)
{
    sub_1402a22d0(array->data, array->data + array->count, arg);
}
