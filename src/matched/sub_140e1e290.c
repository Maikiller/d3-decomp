extern "C" void sub_140175be0(void *);
extern "C" int sub_140170f40(int, int, int);
extern "C" void sub_140170df0(int, int, int, const char *, const char *);
extern char g_141201d20[];
struct String {
    union { char *data; char local[8]; };
    __int64 size, capacity;
    char storage[0x10];
    ~String() {
        if (!(capacity & 0x8000000000000000ULL))
            sub_140175be0(data);
    }
};
struct Object { String sub_140ad8e20(); };
inline void report(const char *format, const char *text) {
    sub_140170df0(2, 3, 0, format, text);
}

void sub_140e1e290(void *, int code, Object *obj) {
    if (code && sub_140170f40(2, 3, 0))
        report(g_141201d20, obj->sub_140ad8e20().data);
}
