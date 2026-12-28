extern char g_140fd3d70[], g_140fd3d40[], g_140fd3b80[];
extern int sub_140170f40(int, int, int);
extern void sub_140170df0(int, int, int, const char *, ...);
extern void sub_14019e800(int, int, const char *, const char *);

void sub_14019e3b0(int code) {
    if (sub_140170f40(5, 3, 0))
        sub_140170df0(5, 3, 0, g_140fd3b80, g_140fd3d40, g_140fd3d70);
    sub_14019e800(code, 0x26b6, g_140fd3d40, g_140fd3d70);
}
