extern char *g_14167d948;
int sub_1403c7c40(void);
void sub_1403c9950(int i, int value) {
    if (sub_1403c7c40()) {
        char *p = g_14167d948;
        *(int *)(p + 0x5c + (__int64)i * 4) = value;
    }
}
