extern void sub_14017db80(char *);

void sub_14027ec20(char *first, char *last)
{
    for (; first != last; first += 24)
        sub_14017db80(first);
}
