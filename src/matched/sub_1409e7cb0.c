struct Strm;
struct State { Strm *strm; char pad[0x10]; void *a; void *b; void *c; };
extern "C" int sub_1409e7cb0(char *strm)
{
    if (!strm)
        return -2;
    char *s = *(char **)(strm + 0x30);
    if (!s || *(char **)s != strm)
        return -2;
#define FREE(x) (*(void (**)(void *, void *))(strm + 0x40))(*(void **)(strm + 0x48), (x))
    if (*(void **)(s + 0x18))
        FREE(*(void **)(s + 0x18));
    if (*(void **)(s + 0x20))
        FREE(*(void **)(s + 0x20));
    if (*(void **)(s + 0x28))
        FREE(*(void **)(s + 0x28));
    FREE(*(void **)(strm + 0x30));
    *(void **)(strm + 0x30) = 0;
    return 0;
}
