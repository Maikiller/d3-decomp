extern char sub_1406e81e0(char *, void *);

char *sub_1403448b0(char *first, char *end, void *key)
{
    while (first != end && !sub_1406e81e0(first, key))
        first += 0xc;
    return first;
}
