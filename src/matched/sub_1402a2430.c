typedef struct { char data[0x2d0]; } Item;
typedef struct { Item *data; __int64 count; } Array;
extern void sub_1402a2310(Item *, Item *, __int64);

void sub_1402a2430(Array *array, __int64 arg)
{
    sub_1402a2310(array->data, array->data + array->count, arg);
}
