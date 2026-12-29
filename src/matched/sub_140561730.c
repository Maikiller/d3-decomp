extern "C" void sub_1401757a0();
extern "C" void *sub_1401757a0_(int, int, int, int);
struct Str { char b[0x210]; };
extern "C" void *sub_1401ba5a0(Str *, void *, const char *);
extern "C" char *sub_1401983c0(void *);
extern "C" int sub_1406ed110(void);
extern "C" void sub_1404093a0(void);
extern "C" void *sub_1401757a0x(int, int, int, int);
extern "C" void sub_140561730(char *p, int flag) {
    Str s;
    char *w = sub_1401983c0(sub_1401ba5a0(&s, p + 0x8, ".BoostsStackPanel.CommunityEventBuff"));
    void (*fn)(char *, int) = *(void (**)(char *, int))(*(char **)w + 0x48);
    int v;
    if (!sub_1406ed110() && flag) v = 1; else v = 0;
    fn(w, v);
    char *d = *(char **)(w + 0x538);
    if (!d) {
        d = (char *)((void *(*)(int, int, int, int))sub_1401757a0)(0x40, 0x4, 0, 0x1);
        *(char **)(w + 0x538) = d;
    }
    *(void (**)(void))(d + 0x20) = sub_1404093a0;
}
