extern "C" char *g_14166ef98;
extern "C" char sub_1406e81e0(void *, void *);
extern "C" int sub_1402f9cb0(void *name)
{
    for (int i = 0; i < *(int *)(g_14166ef98 + 0x238); i++)
        if (sub_1406e81e0(*(char **)(g_14166ef98 + 0x230) + (long long)i * 0x2d0, name))
            return i;
    return 0xffffffff;
}
