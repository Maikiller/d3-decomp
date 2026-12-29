extern __int64 g_1414127c8;
extern void (*g_140fc16b8)(void *);
__int64 sub_140c23130(void)
{
    unsigned info[12];
    if (g_1414127c8 < 0) {
        g_140fc16b8(info);
        g_1414127c8 = info[10];
}
    return g_1414127c8;
}
