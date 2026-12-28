typedef struct { char data[376]; } Item;
extern void sub_14029d1e0(Item *, Item *, __int64, void *);

void sub_1402a1cd0(Item *first, Item *last, void *dest)
{
    sub_14029d1e0(first, last, last - first, dest);
}
