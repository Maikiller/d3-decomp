typedef struct { char data[728]; } Item;
extern void sub_14029e360(Item *, Item *, __int64, void *);

void sub_1402a1d90(Item *first, Item *last, void *dest)
{
    sub_14029e360(first, last, last - first, dest);
}
