extern void sub_14017db80(char *);

void sub_14027eb70(char *first, char *last)
{
    for (;
    first != last;
    first += 0x20)
        sub_14017db80(first + 8);
}
