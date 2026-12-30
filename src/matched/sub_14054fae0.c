struct Str {
    char d[0x18];
    Str(const char *);
    ~Str();
    Str(int, const char *const);
    struct Tag {};
    __forceinline Str(int id, const char *s, Tag) : Str(id, s) {}
    void sub_14017dbf0(const char *);
    const char *sub_14017dce0() const;
};
int sub_14019cd20(void *);
void *sub_140197c40(void *);
void *sub_1401e64d0(void *);
int *sub_140530370(void *);
int sub_140701fe0(int);
extern char g_14166ee98;
void sub_140297c40(void *, void *, const char *, int, int, int);
extern char g_141056a20[], g_141056a38[];
extern "C" void sub_14054fae0(void *a) {
    if (sub_14019cd20(a)) {
        void *x = sub_1401e64d0(sub_140197c40(a));
        if (x) {
            Str name(g_141056a20);
            if (*sub_140530370(x) == 1)
                name.sub_14017dbf0(g_141056a38);
            Str text(sub_140701fe0(0x306), name.sub_14017dce0(), Str::Tag());
            sub_140297c40(&g_14166ee98, a, text.sub_14017dce0(), 1, 1, 1);
        }
    }
}
