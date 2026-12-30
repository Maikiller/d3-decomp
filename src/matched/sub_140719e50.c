typedef unsigned __int64 Size;
struct Str {
    char *ptr;
    Size length;
    Size capacity : 63, local : 1;
    char buffer[16];
    Str() : length(0) {
        ptr = buffer;
        capacity = 15;
        local = 1;
        buffer[0] = 0;
    }
    ~Str();
};
extern "C" {
    void sub_140175be0(void *);
    bool sub_1408c7e30(unsigned, const char *, void *);
    bool sub_14071a0b0(const char *, unsigned *, Str *);
    int sub_140170f40(int, int, int);
    void sub_140170df0(int, int, int, const char *, ...);
    bool sub_1408c7e50(unsigned, unsigned, void *);
    unsigned sub_140719ce0(const char *);
    bool sub_1408c7e70(unsigned, unsigned, unsigned, void *);
    extern char g_141088cf8[];
}
inline Str::~Str() { if (!local) sub_140175be0(ptr); }
extern "C" bool sub_140719e50(unsigned type, const char *name, void *out) {
    if (sub_1408c7e30(type, name, out)) return true;
    unsigned ids[2];
    Str text;
    if (!sub_14071a0b0(name, ids, &text)) {
        if (sub_140170f40(2, 3, 0)) sub_140170df0(2, 3, 0, g_141088cf8, name);
        return false;
    }
    if (!text.length) return sub_1408c7e50(type, ids[1], out);
    return sub_1408c7e70(type, ids[1], sub_140719ce0(text.ptr), out);
}
