typedef int (*Method)(void *, int);
int sub_140d25690(void *context, char *p)
{
    char *item = *(char **)(p + 0x28);
    Method **object = *(Method ***)(item + 0x8);
    return (*object)[4](object, *(int *)(item + 0x10)) < 0 ? 0x31 : 0;
}
