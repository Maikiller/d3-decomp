extern "C" { extern char g_140fc6ead[]; void sub_140175be0(void *, int, const char *, int, const char *); void sub_140175470(void *, unsigned __int64); }
struct String {
    char *data; char pad[8]; unsigned __int64 size, cap;
    ~String() {
        if (cap > 0xf) sub_140175be0(data, 0, g_140fc6ead, 0, g_140fc6ead);
        size = 0;
        cap = 0xf;
        *(char *)this = 0;
    }
};
extern "C" char g_140fc9098[];
struct Obj {
    void *vt;
    String s;
    __forceinline ~Obj() { vt = g_140fc9098; }
};
extern "C" Obj *sub_140130b00(Obj *self, unsigned flags) {
    self->~Obj();
    if (flags & 1) sub_140175470(self, 0x40);
    return self;
}
