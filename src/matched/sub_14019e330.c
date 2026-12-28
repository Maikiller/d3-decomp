extern char g_140fd3d28[], g_140fd3d10[], g_140fd3b80[];
extern int sub_140170f40(int, int, int);
extern void sub_140170df0(int, int, int, const char *, ...);
extern void sub_14019e800(int, int, const char *, const char *);

void sub_14019e330(int code) {
    if (sub_140170f40(5, 3, 0))
        sub_140170df0(5, 3, 0, g_140fd3b80, g_140fd3d10, g_140fd3d28);
    sub_14019e800(code, 0x26b5, g_140fd3d10, g_140fd3d28);
}
