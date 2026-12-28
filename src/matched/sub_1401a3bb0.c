void sub_1401a3bb0(char *p, int v)
{
    *(int *)(p + 0x80) = v < 0 ? 0 : (v > 1 ? 1 : v);
}
void sub_1401a3bd0(char *p, int v)
{
    *(int *)(p + 8) = v < 0 ? 0 : (v > 6 ? 6 : v);
}
