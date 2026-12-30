struct Str {
    char d[0x20];
    Str();
    ~Str();
    Str(int, const char *);
    struct Tag {};
    __forceinline Str(int id, const char *s, Tag) : Str(id, s) {}
    const char *sub_14017de10(const char *, const char *);
    const char *sub_14017dce0() const;
};
struct Path { char d[0x208]; Path(const char *, const char *); };
int sub_14019cd20(const void *);
char *sub_140197ef0(void *);
char *sub_1405003a0(void *);
int sub_140701fe0(int);
extern void *g_14166ef38;
extern char g_1415ab680;
extern char g_141041138[];
extern const char *g_1410410c0[];
struct Widget { void *vt; };
typedef void (*SetFn)(Widget *, const char *, int);
__forceinline void call(SetFn f, int n, Widget *w, const char *s) { f(w, s, n); }
Widget *sub_140198140(Path *);
extern "C" void sub_1402d5190(void *a, const char *b, const char *c) {
    if (sub_14019cd20(a) && g_14166ef38 && sub_14019cd20(&g_1415ab680)) {
        char *x = sub_1405003a0(sub_140197ef0(a));
        if (x) {
            int idx = *(int *)(x + 0xc80);
            if (sub_14019cd20(b)) {
                Path p(b, Str().sub_14017de10(g_141041138, c));
                if (sub_14019cd20(&p)) {
                    Str text(sub_140701fe0(0x30e), g_1410410c0[idx], Str::Tag());
                    Widget *w = sub_140198140(&p);
                    void (*f)(Widget *, const char *, int) = *(void (**)(Widget *, const char *, int))((char *)w->vt + 0x120);
                    call(f, 0, w, text.sub_14017dce0());
                }
            }
        }
    }
}
