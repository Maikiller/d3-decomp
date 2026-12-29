struct Strm;
struct State { Strm *strm; char pad[0x10]; void *a; void *b; void *c; };
extern "C" int sub_1409e8100(char *strm)
{
    if (!strm)
        return -2;
    char *s = *(char **)(strm + 0x30);
    if (!s || *(char **)s != strm)
        return -2;
#define FREE(x) (*(void (**)(void *, void *))(strm + 0x40))(*(void **)(strm + 0x48), (x))
    if (*(void **)(s + 0xc50))
        FREE(*(void **)(s + 0xc50));
    if (*(void **)(s + 0xc58))
        FREE(*(void **)(s + 0xc58));
    if (*(void **)(s + 0xc60))
        FREE(*(void **)(s + 0xc60));
    FREE(*(void **)(strm + 0x30));
    *(void **)(strm + 0x30) = 0;
    return 0;
}
