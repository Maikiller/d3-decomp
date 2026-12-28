typedef struct { char data[0x178]; } Item;
typedef struct { Item *data; __int64 count; } Array;
extern void sub_1402a22f0(Item *, Item *, __int64);

void sub_1402a23f0(Array *array, __int64 arg)
{
    sub_1402a22f0(array->data, array->data + array->count, arg);
}
