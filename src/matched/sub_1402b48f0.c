struct Str;
struct Str {
    char *data;
    char buf[0x200];
    void sub_1401ba4e0(const char *, const char *);
    __forceinline Str &operator=(const Str &o) { if (this != &o) sub_1401ba4e0(o.data, o.buf); return *this; }
};
Str sub_1401ba430(const Str &, const char *);
extern "C" void sub_1402b48f0(char *self, const Str &name)
{
    *(Str *)(self + 0x248) = name;
    Str content = sub_1401ba430(name, "NewsEntryContextMenuContent");
    *(Str *)(self + 0x450) = content;
    Str list = sub_1401ba430(content, "NewsEntryContextMenuList");
    *(Str *)(self + 0x658) = list;
}
