typedef unsigned __int64 U;
extern "C" void sub_140175be0(void *);
struct ErrorData {
    void *code;
    char *ptr;
    U length;
    __int64 capacity;
    char local[0x10];
    __forceinline ~ErrorData() { if (capacity >= 0) sub_140175be0(ptr); }
};
struct sub_14090c8d0 : ErrorData { sub_14090c8d0(int); };
typedef sub_14090c8d0 Error;
struct Callback {
    __forceinline void operator()(const sub_14090c8d0 &e) { void (*f)(const sub_14090c8d0 &, void *) = fn; f(e, storage); }
    void (*fn)(const Error &, void *);
    void *table;
    char storage[0x10];
};
struct Item {
    virtual void v0();
};
struct Service {
    virtual Item *get();
    virtual bool ready();
};
struct Manager {
    virtual void v0();
    virtual void v1();
    virtual Service *find(int);
};
struct sub_140edb2b0 { char data[0x28]; sub_140edb2b0(Callback *); };
typedef sub_140edb2b0 Request;
struct sub_1409ae1f0 { char data[0x130 - 0x60]; ~sub_1409ae1f0(); };
struct sub_1409adf60 : sub_1409ae1f0 { sub_1409adf60(); };
typedef sub_1409adf60 Text;
extern "C" Manager *sub_140920bb0();
extern "C" int sub_14090cf80(void *, void *);
extern "C" void sub_140920df0(int, void *, void *, Text *);
extern "C" void sub_140f3ef80(int, Text *, void *);
extern char g_1414270b8[];
extern "C" void sub_140f21400(int id, void *a, Callback *cb, void *ctx) {
    Manager *m = sub_140920bb0();
    Service *(*find)(Manager *, int) = (*(Service *(***)(Manager *, int))m)[2];
    Service *s = find(m, id);
    if (!s) {
        (*cb)(Error(0xbd3));
        return;
    }
    Item *x = s->get();
    if (!x) {
        (*cb)(Error(0x76c));
        return;
    }
    if (!s->ready()) {
        (*cb)(Error(0xbcd));
        return;
    }
    int h = sub_14090cf80(x, new Request(cb));
    Text text;
    sub_140920df0(h, g_1414270b8, ctx, &text);
    sub_140f3ef80(id, &text, a);
}
