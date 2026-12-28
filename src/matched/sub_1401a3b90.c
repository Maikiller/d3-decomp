void sub_1401a3b90(char *p, int v)
{
    *(int *)(p + 0x4c) = v < 0 ? 0 : (v > 1 ? 1 : v);
}
