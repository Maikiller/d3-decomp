extern "C" char g_14120bce0[];
typedef int (*Method)(void *, void *, void *, char *);
int sub_140ebb390(Method **p, void *a, void *b) noexcept {
    return (*p)[0x30 / sizeof(Method)](p, a, b, g_14120bce0);
}
