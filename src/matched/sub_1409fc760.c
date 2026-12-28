typedef char (*Method)(void *);
void sub_1409fc760(char **p)
{
    if ((*(Method *)(*p + 0x28))(p))
        *(int *)((char *)p + 0x150) = 0;
}
