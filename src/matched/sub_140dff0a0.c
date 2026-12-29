extern "C" void *g_140fce128[];
struct VTable { void (*manage)(void *, void *, int); };
struct Function {
    void *invoke;
    void *table;
    char storage[0x10];
    Function(Function &&o) {
        void (*fn)(void *, void *, int) = ((VTable *)o.table)->manage;
        fn(storage, o.storage, 2);
        invoke = o.invoke;
        table = o.table;
        o.invoke = 0;
        o.table = g_140fce128;
    }
    ~Function();
};
struct sub_140ee4920 { char d[0x28]; sub_140ee4920(sub_140ee4920 &&); ~sub_140ee4920(); };
struct sub_14095a220 { char d[0x38]; sub_14095a220(sub_14095a220 &&); ~sub_14095a220(); };
struct Inner {
    Function fn;
    sub_140ee4920 m1;
    sub_14095a220 m2;
    void *tail;
    Inner(Function &&f, sub_140ee4920 &&a, sub_14095a220 &&b, void *const &t)
        : fn((Function &&)f), m1((sub_140ee4920 &&)a), m2((sub_14095a220 &&)b), tail(t) {}
};
struct Bound {
    void *head;
    Inner inner;
    Bound(void *const &h, void *const &t, sub_14095a220 &&b, sub_140ee4920 &&a, Function &&f)
        : head(h), inner((Function &&)f, (sub_140ee4920 &&)a, (sub_14095a220 &&)b, t) {}
    Bound(Bound &&);
    ~Bound();
};
extern "C" Bound sub_140dff0a0(void *const &h, void *const &t, int tag, sub_14095a220 &&b, sub_140ee4920 &&a, Function &&f)
{
    return Bound(h, t, (sub_14095a220 &&)b, (sub_140ee4920 &&)a, (Function &&)f);
}
