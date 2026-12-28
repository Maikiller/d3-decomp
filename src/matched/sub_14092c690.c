extern int (*g_140fc1fd8)(void *, unsigned, int *);
char sub_14092c690(void *p)
{
    int mode = 1;
    return g_140fc1fd8(p, 0x8004667e, &mode) == 0;
}
