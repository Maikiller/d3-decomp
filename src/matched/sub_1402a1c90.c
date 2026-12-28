typedef struct { char data[96]; } Item;
extern void sub_14029c800(Item *, Item *, __int64, void *);

void sub_1402a1c90(Item *first, Item *last, void *dest)
{
    sub_14029c800(first, last, last - first, dest);
}
