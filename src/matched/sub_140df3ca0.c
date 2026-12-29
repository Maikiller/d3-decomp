extern "C" void sub_140175be0(void *);
extern "C" int sub_140170f40(int, int, int);
extern "C" void sub_140170df0(int, int, int, const char *, const char *);
extern char g_1411ff0c0[];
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
    sub_140170df0(3, 3, 0, format, text);
}

void sub_140df3ca0(Object *obj, int *code) {
    if (*code && sub_140170f40(3, 3, 0))
        report(g_1411ff0c0, obj->sub_140ad8e20().data);
}
