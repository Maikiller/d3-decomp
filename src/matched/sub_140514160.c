typedef struct T { const char *s; void *x; } T;
extern T tab_14105d8b0[];
__declspec(dllimport) int __stdcall imp_cmp(const char*, const char*);
int sub_140514160(const char *n) {
    int i;
    for (i = 0; tab_14105d8b0[i].s; i++)
        if (!imp_cmp(n, tab_14105d8b0[i].s)) return i;
    return -1;
}
