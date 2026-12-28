extern int (*g_140fc2040)(void *, int, int, int *, int);
extern int (*g_140fc2030)(void);
extern void sub_140eb5840(const char *, int);
int sub_140eb5ee0(char *p, int value)
{
    if (g_140fc2040(*(void **)(p + 0x8), 0x6, 0x1, &value, 4) == -1) {
        sub_140eb5840("SetNoDelay failed", g_140fc2030());
        return 0;
    }
    return 1;
}
