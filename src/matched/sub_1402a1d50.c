typedef struct { char data[720]; } Item;
extern void sub_14029dfd0(Item *, Item *, __int64, void *);

void sub_1402a1d50(Item *first, Item *last, void *dest)
{
    sub_14029dfd0(first, last, last - first, dest);
}
