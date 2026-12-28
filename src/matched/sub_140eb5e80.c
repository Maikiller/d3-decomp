extern int (*g_140fc2040)(void *, int, int, int *, int);
extern int (*g_140fc2030)(void);
extern void sub_140eb5840(const char *, int);
int sub_140eb5e80(char *p, int value)
{
    if (g_140fc2040(*(void **)(p + 0x8), 0xffff, 0x20, &value, 4) == -1) {
        sub_140eb5840("SetBroadcast() failed", g_140fc2030());
        return 0;
    }
    return 1;
}
