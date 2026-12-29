extern int (*g_140fc1fc8)(void *, int, int, char *, int *);
extern int (*g_140fc2040)(void *, int, int, const char *, int);
char sub_14092c740(void *s, int value) {
    int old = 0;
    int len = 4;
    int r = g_140fc1fc8(s, 0xffff, 0x1001, (char *)&old, &len);
    if (!r && old != value) {
        len = 4;
        r = g_140fc2040(s, 0xffff, 0x1001, (const char *)&value, len);
    }
    return r == 0;
}
