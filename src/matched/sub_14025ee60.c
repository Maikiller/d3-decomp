struct sub_14017db80 { void *d[3]; ~sub_14017db80(); };
struct sub_14017dac0;
struct sub_14017db00 : sub_14017db80 { sub_14017db00(); sub_14017dac0 &sub_14017de10(const char *, ...); };
struct sub_14017dac0 : sub_14017db80 { sub_14017dac0(const sub_14017dac0 &); };
struct sub_1406dfc10r : sub_14017db80 { const char *sub_14017dce0(); };
extern "C" sub_1406dfc10r sub_1406dfc10();
extern "C" sub_14017dac0 sub_14025ee60()
{
    return sub_14017db00().sub_14017de10("%s\\Prefetch.dat", sub_1406dfc10().sub_14017dce0());
}
