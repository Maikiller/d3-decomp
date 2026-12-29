void sub_1403c7540(char *);

void sub_1403c7510(char *items)
{
    unsigned __int64 count = 2;
    do {
        sub_1403c7540(items);
        items += 0x58;
    } while (--count);
}
