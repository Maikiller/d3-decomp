typedef struct { char data[744]; } Item;
extern void sub_14029c210(Item *, Item *, __int64, void *);

void sub_1402a1c50(Item *first, Item *last, void *dest)
{
    sub_14029c210(first, last, last - first, dest);
}
