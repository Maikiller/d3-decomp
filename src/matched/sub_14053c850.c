extern "C" int sub_14019cd20(void *);
extern "C" int sub_140701fe0(int);
extern "C" char g_141060d10[], g_14166ee98;

extern "C" void *sub_14017dce0(void *);
extern "C" void sub_140297c40(void *, void *, void *, int, int, int);
struct sub_14017db80 { char data[0x18]; ~sub_14017db80(); };
struct sub_140701160 : sub_14017db80 {
    sub_140701160(int, char *);
};
extern "C" void sub_14053c850(void *p) {
    if (sub_14019cd20(p)) {
        sub_140701160 str(sub_140701fe0(0x306), g_141060d10);
        sub_140297c40(&g_14166ee98, p, sub_14017dce0(&str), 1, 1, 1);
    }
}
