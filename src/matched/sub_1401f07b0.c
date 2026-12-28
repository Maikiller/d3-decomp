extern void sub_1401f0fb0(char *);

void sub_1401f07b0(char *first, char *end)
{
    for (; first != end; first += 0x58)
        sub_1401f0fb0(first);
}
