typedef struct { char data[0xa8]; } Item;
extern void sub_1401f8240(Item *);

void sub_14029fe20(Item *first, Item *last)
{
    for (; first != last; ++first)
        sub_1401f8240(first);
}
