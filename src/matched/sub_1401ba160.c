void sub_1401ba1a0(void *, __int64);
void sub_1401ba160(char *self, int i)
{
    __int64 offset = 0x238LL * i;
    if (!*(int *)(*(char **)(self + 32) + offset + 0x230)) sub_1401ba1a0(self, offset);
}
