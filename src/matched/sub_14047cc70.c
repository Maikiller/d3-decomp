extern "C" { void sub_1401ff020(void *); void sub_1401ff980(void *); void sub_14017db00(void *); void sub_14017db80(void *); void sub_1407f7f90(void *); void sub_1407f8670(void *); }
struct Src { void *data[0x2d0 / 8]; Src() { sub_1401ff020(this); } ~Src() { sub_1401ff980(this); } };
struct Name { char data[0x18]; Name() { sub_14017db00(this); } ~Name() { sub_14017db80(this); } };
struct Details { char data[0x30]; Details() { sub_1407f7f90(this); } ~Details() { sub_1407f8670(this); } };
struct Target { Src s; };
struct Event {
    int id = -1;
    Src source;
    Name name;
    int status = 0, index = -1;
    Details details;
    void *begin = 0, *end = 0;
    Target target;
    int flags = 0;
    void sub_14047a490(char *);
    void sub_14047bff0(int);
};
struct sub_14020b7b0 { char data[0x20]; ~sub_14020b7b0(); };
struct Mid { sub_14020b7b0 n; __forceinline ~Mid() {} };
struct Text { Mid n; __forceinline ~Text() {} };
extern "C" Text sub_14049e7c0();
extern char g_141056588[];
extern "C" void sub_140520690(char *, int, const Text &, int);
struct List { char *items; size_t count; };
void sub_14047cc70(int code, List *list) {
    if (code == 0) {
        for (unsigned i = 0; i < list->count; ++i) {
            char *entry = list->items + (size_t)i * 0x320;
            Event event;
            event.sub_14047a490(entry);
            event.sub_14047bff0(0);
        }
    } else {
        sub_140520690(g_141056588, code, sub_14049e7c0(), 0);
    }
}
