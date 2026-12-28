typedef struct { char data[0xa8]; } Item;
typedef struct { Item *data; __int64 count, capacity; } Array;
extern void sub_14029fe20(Item *, Item *, unsigned char);
extern void sub_140175be0(void *);

void sub_1402a2b10(Array *array, void *a, void *b, void *c, unsigned char flag)
{
    sub_14029fe20(array->data, array->data + array->count, flag);
    if (array->capacity >= 0)
        sub_140175be0(array->data);
    array->data = 0;
}
