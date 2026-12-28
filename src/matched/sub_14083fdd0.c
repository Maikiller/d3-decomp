extern char sub_140208c30(char *, void *);

char *sub_14083fdd0(char *first, char *end, void *key)
{
    while (first != end && !sub_140208c30(first, key))
        first += 0x28;
    return first;
}
