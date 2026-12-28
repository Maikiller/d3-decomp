extern "C" {
extern char g_141158d70, g_14108b940;
struct sub_140ad10f0;
void *sub_140ad1360(const sub_140ad10f0 &, const char *);
void sub_140ad1230(void *, void *);
void sub_1402ae450(void *);
void sub_140a4fd90(void *, void *);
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
extern "C" void sub_140a54ff0(char *dst, char *src) {
    src != dst ? (void)0 : Check() = sub_140ad1360(
        sub_140ad10f0(3, &g_141158d70, 0xe62), &g_14108b940);
    sub_140a4fd90(dst + 0x8, src + 0x8);
}
