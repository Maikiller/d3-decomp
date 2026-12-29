extern char *g_1414150b0;
extern char g_1411b9bf0;
void sub_140c7a7e0(void *, void *, const char *, int);
static __forceinline void release(void *p, int line) {
    sub_140c7a7e0(*(void **)(g_1414150b0 + 0xd8), p, &g_1411b9bf0, line);
}
int sub_140d11630(char *p) {
    void **first = (void **)(p + 0x20);
    void **second = (void **)(p + 0x28);
    if (*first) {
        release(*first, 0x50);
        *first = 0;
    }
    if (*second) {
        release(*second, 0x58);
        *second = 0;
    }
    release(p, 0x5c);
    return 0;
}
