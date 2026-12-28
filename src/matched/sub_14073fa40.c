extern char *sub_14073ee90(void *);
extern const char g_140fc6ead[];
extern void sub_140171830(int, const char *, int, int);
__declspec(noreturn) void sub_140176250(int);

int sub_14073fa40(void *p, int index) {
    if ((unsigned)index > 0x3f) {
        sub_140171830(0, g_140fc6ead, 0xadd, 1);
        sub_140176250(1);
    }
    char *table = sub_14073ee90(p);
    if (!table)
        return -1;
    return *(int *)(table + 0xb410 + (__int64)index * 8);
}
