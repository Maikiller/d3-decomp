extern int (*g_140fc1fd8)(void *, unsigned, int *);
int sub_140c6bc40(void *p, int mode)
{
    mode = mode != 0;
    return g_140fc1fd8(p, 0x8004667e, &mode);
}
