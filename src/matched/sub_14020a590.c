typedef struct { char data[128]; } Item;
extern void sub_140208ea0(Item *, Item *, __int64, void *);

void sub_14020a590(Item *first, Item *last, void *dest)
{
    sub_140208ea0(first, last, last - first, dest);
}
