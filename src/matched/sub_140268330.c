extern void sub_14017db80(char *);

void sub_140268330(char *first, char *last)
{
    for (;
    first != last;
    first += 0x28)
        sub_14017db80(first);
}
