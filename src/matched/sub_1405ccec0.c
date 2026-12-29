struct Tag {};
extern "C" void sub_1401fe410(char *, char *, Tag);
extern "C" void sub_140175be0(char *);
struct sub_1401ff980 { ~sub_1401ff980(); };
struct sub_1405ccec0 {
    char head[0x10];
    sub_1401ff980 member;
    ~sub_1405ccec0();
};
sub_1405ccec0::~sub_1405ccec0() {
    char *p = (char *)this;
    char *data = *(char **)(p + 0x2e0);
    Tag tag;
    sub_1401fe410(data, data + *(unsigned __int64 *)(p + 0x2e8) * 0x160, tag);
    if (*(__int64 *)(p + 0x2f0) >= 0) {
        sub_140175be0(*(char **)(p + 0x2e0));
        *(char **)(p + 0x2e0) = 0;
    }
}
