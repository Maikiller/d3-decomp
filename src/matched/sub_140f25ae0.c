extern "C" {
extern char g_141219af0, g_14108b940;
struct sub_140ad10f0;
void *sub_140ad1360(const sub_140ad10f0 &, const char *);
void sub_140ad1230(void *, void *);
void sub_1402ae450(void *);
void sub_140af7270(void *, void *);
void sub_140608ca0(void *, void *);
}

#pragma code_seg(".aux")
struct sub_140ad10f0 {
    char buffer[0x40];
    sub_140ad10f0(int level, const char *file, int line);
    ~sub_140ad10f0() noexcept(false) { sub_1402ae450(this); }
};
struct Check {
    void operator=(void *msg) { sub_140ad1230(this, msg); }
};
#pragma code_seg()
extern "C" void sub_140f25ae0(char *dst, char *src) {
    src != dst ? (void)0 : Check() = sub_140ad1360(
        sub_140ad10f0(3, &g_141219af0, 0x1aa), &g_14108b940);
    sub_140608ca0(dst + 0x18, src + 0x18);
    sub_140608ca0(dst + 0x30, src + 0x30);
    sub_140af7270(dst + 0x8, src + 0x8);
}
