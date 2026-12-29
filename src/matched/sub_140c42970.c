typedef int (*Query)(void *, void *, int, int, __int64 *);
__int64 sub_140c42970(void *p, void *arg) {
    __int64 result;
    if (p && !(*(Query *)(*(char **)(p) + 0x68))(p, arg, 3, 0, &result))
        return result;
    return -1;
}
