extern char *g_1414150b0;
extern char g_1411b9b00;
void sub_140c7a7e0(void *, void *, const char *, int);
static __forceinline void release(void *p, int line) {
    sub_140c7a7e0(*(void **)(g_1414150b0 + 0xd8), p, &g_1411b9b00, line);
}
int sub_140d10fb0(char *p) {
    void **first = (void **)(p + 0xc8);
    void **second = (void **)(p + 0xd0);
    if (*first) {
        release(*first, 0x67);
        *first = 0;
    }
    if (*second) {
        release(*second, 0x6d);
        *second = 0;
    }
    release(p, 0x71);
    return 0;
}
