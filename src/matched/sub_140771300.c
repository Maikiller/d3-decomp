extern "C" {
void sub_14017db00(void *);
extern void *g_1417aa4e0;
void *sub_1406fe1c0(void *, int, int);
void sub_14017db80(void *);
int sub_14087e5e0(int);
void *sub_14017dce0(void *);
int sub_1407011b0(int, void *, void *);
void sub_1406ff870(void *, void **);
void sub_14017dba0(void *, void *);
}
struct String {
    char storage[0x18];
    String() { sub_14017db00(this); }
    ~String() { sub_14017db80(this); }
};
extern "C" String sub_14087e590(void *, int);
struct Handle {
    void *p;
    Handle(int id) : p(sub_1406fe1c0(g_1417aa4e0, id, 0)) {}
    ~Handle() { void *t = p; sub_1406ff870(g_1417aa4e0, &t); }
};
extern "C" int sub_140771300(int id, int mode, void *arg)
{
    String text;
    Handle entry(id);
    sub_14017dba0(&text, &sub_14087e590(entry.p, mode));
    int type = sub_14087e5e0(id);
    return sub_1407011b0(type, sub_14017dce0(&text), arg);
}
