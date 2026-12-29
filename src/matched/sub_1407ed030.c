extern "C" int (*g_140fc2128)(const char *);
extern "C" bool sub_1407ee230(void *, void *, void *);
extern "C" int sub_140170f40(int, int, int);
extern "C" void sub_140170df0(int, int, int, const char *, int, int, const char *);
extern "C" const char g_1410bb840[];
struct Info {
    int a;
    int b;
    int c;
    const char *p;
    int d;
    int e;
    int f;
    Info() : e(-1), f(0) {}
};
void sub_1407ed030(void *self, const char *name, void *x, int c)
{
    Info i;
    i.a = g_140fc2128(name);
    i.b = 0x7;
    i.c = c;
    i.p = name;
    i.d = 0;
    if (!sub_1407ee230(self, &i, x)) {
        if (sub_140170f40(0x5, 0x3, 0))
            sub_140170df0(0x5, 0x3, 0, g_1410bb840, i.a, i.b, name);
    }
}
