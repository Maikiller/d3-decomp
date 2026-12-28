char *sub_1401b6750(char *self, int i, int j, int k)
{
    char *a = *(char **)(self + ((__int64)k + 7) * 24);
    char **b = *(char ***)(a + (__int64)j * 0x190 + 0x188);
    return *(char **)(*b + 0x88) + (__int64)i * 0xf8;
}
