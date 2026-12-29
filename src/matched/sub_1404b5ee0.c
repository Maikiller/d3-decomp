extern "C" int sub_1401741e0();
extern "C" const char *sub_140174cd0(int);
extern "C" void sub_14017db00(void *);
extern "C" void sub_14017db80(void *);
extern "C" const char *sub_14017dce0(void *);
extern "C" void sub_14017de10(void *, const char *, ...);
struct Str {
    char *p;
    char d[0x8];
    Str() { sub_14017db00(this); }
    ~Str() { sub_14017db80(this); }
    Str(const Str &);
};
extern "C" Str sub_1404b8b40();
extern "C" Str sub_1404b5ee0()
{
    const char *region = sub_140174cd0(sub_1401741e0());
    Str r;
    sub_14017de10(&r, "http://nydus.battle.net/D3/%s/client/support?targetRegion=%s", region, sub_14017dce0(&sub_1404b8b40()));
    return r;
}
