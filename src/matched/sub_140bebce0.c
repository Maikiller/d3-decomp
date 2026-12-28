extern bool sub_140179080(void *, int);

bool sub_140bebce0(char *p)
{
    char *child = *(char **)(p + 0x30);
    if (child)
        return !sub_140179080(child + 0x30, 0);
    return false;
}
