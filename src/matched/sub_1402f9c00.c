extern "C" char *g_14166ef98;
extern "C" char sub_1406e81e0(void *, void *);
extern "C" int sub_1402f9c00(void *name)
{
    for (int i = 0; i < *(int *)(g_14166ef98 + 0x208); i++)
        if (sub_1406e81e0(*(char **)(g_14166ef98 + 0x200) + (long long)i * 0x2e8, name))
            return i;
    return 0xffffffff;
}
