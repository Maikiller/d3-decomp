typedef void *(*Method)(void *);

void *sub_140b254b0(char *p)
{
    Method **obj = *(Method ***)(p + 0x108);
    Method **other = (*obj)[0x110 / 8](obj);
    return (*other)[0x48 / 8](other);
}
