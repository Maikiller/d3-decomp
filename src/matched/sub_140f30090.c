typedef unsigned __int64 u64;
extern "C" void sub_140175be0(void *);
void *sub_140175460(u64);
struct Text {
    void *data;
    u64 size;
    __int64 capacity;
    __forceinline ~Text() { if (capacity >= 0) sub_140175be0(data); }
};
struct Error { int code; Text text; u64 more[2]; };
Error sub_14090c8d0(int);
struct Callback {
    void (*invoke)(const Error &, void *);
    void *unused;
    char storage[1];
    __forceinline void operator()(const Error &e) { void (*fn)(const Error &, void *) = invoke; fn(e, storage); }
};
struct Object { virtual void *first(); virtual bool second(); };
struct Registry;
struct Table { void *f0, *f1; Object *(*find)(Registry *, unsigned); };
struct Registry { Table *table; };
struct sub_140edb2b0 {
    char data[0x28];
    sub_140edb2b0(Callback &);
    static void *operator new(u64 n) { return sub_140175460(n); }
    static void operator delete(void *);
};
struct sub_1409ae1f0 { char data[0xd0]; ~sub_1409ae1f0(); };
struct sub_1409adf60 : sub_1409ae1f0 { sub_1409adf60(); };
extern "C" Registry *sub_140920bb0();
extern "C" unsigned sub_14090cf80(void *, sub_140edb2b0 *);
extern "C" void sub_140920df0(unsigned, void *, int, sub_1409adf60 &);
extern "C" void sub_140f41310(unsigned, sub_1409adf60 &, void *);
extern "C" void sub_140f30090(unsigned id, void *name, void *extra, Callback &cb)
{
    Registry *r = sub_140920bb0();
    Object *(*find)(Registry *, unsigned) = r->table->find;
    Object *o = find(r, id);
    if (!o) {
        cb(sub_14090c8d0(0xbd3));
        return;
    }
    void *target = o->first();
    if (!target) {
        cb(sub_14090c8d0(0x76c));
        return;
    }
    if (!o->second()) {
        cb(sub_14090c8d0(0xbcd));
        return;
    }
    unsigned token = sub_14090cf80(target, new sub_140edb2b0(cb));
    sub_1409adf60 msg;
    sub_140920df0(token, name, 0, msg);
    sub_140f41310(id, msg, extra);
}
