extern void sub_14017db80(char *);

void sub_14026adf0(char *first, char *last)
{
    for (;
    first != last;
    first += 0x238)
        sub_14017db80(first + 0x10);
}
