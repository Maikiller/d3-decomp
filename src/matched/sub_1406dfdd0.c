struct sub_14017db80 { void *d[3]; ~sub_14017db80(); };
struct sub_14017dac0;
struct sub_14017db00 : sub_14017db80 { sub_14017db00(); sub_14017dac0 &sub_14017de10(const char *, ...); };
struct sub_14017dac0 : sub_14017db80 { sub_14017dac0(const sub_14017dac0 &); };
struct sub_1406dfe70r : sub_14017db80 { const char *sub_14017dce0(); };
extern "C" sub_1406dfe70r sub_1406dfe70();
extern "C" sub_14017dac0 sub_1406dfdd0()
{
    return sub_14017db00().sub_14017de10("%s\\Shaders", sub_1406dfe70().sub_14017dce0());
}
