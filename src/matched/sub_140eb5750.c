extern int (*g_140fc1fc0)(unsigned __int64, char *, int, int), (*g_140fc2030)(void);
extern char g_14120b4f8[];
void sub_140eb5840(char *, int);
int sub_140eb5750(char *p, char *data, int len, int *out) {
    int n = g_140fc1fc0(*(unsigned __int64 *)(p + 0x8), data, len, 0);
    if (n != -1) {
        *out = n;
        return 0;
    } *out = 0;
    int e = g_140fc2030();
    if (e == 0x2733) return 2;
    sub_140eb5840(g_14120b4f8, e);
    return 1;
}
