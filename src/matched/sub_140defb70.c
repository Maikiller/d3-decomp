struct Mutex { void sub_1401204a0(); void sub_1401204b0(); };
struct ULock {
    Mutex *m; bool owns;
    ULock(Mutex &x) : m(&x), owns(true) { m->sub_1401204a0(); }
    ~ULock() { if (owns) m->sub_1401204b0(); }
    ULock &operator=(ULock &&o) {
        if (owns) m->sub_1401204b0();
        m = o.m; owns = o.owns; o.m = 0; o.owns = false;
        return *this;
    }
};
struct Str {
    char d[0x20];
    void sub_140934650(const Str &);
    void sub_1409353b0();
    Str(const Str &o) { sub_140934650(o); }
    ~Str() { sub_1409353b0(); }
};
struct Conn;
struct Holder { Conn *sub_14010e1b0(); };
void *sub_140ed0fb0(Conn *, Str *);
void sub_140ed0930(Conn *, Str *);
__forceinline void *find(Conn *c, Str &k) { return sub_140ed0fb0(c, &k); }
__forceinline void add(Conn *c, Str &k) { sub_140ed0930(c, &k); }
struct Self { Conn *conn() { return (*(Holder **)((char *)this + 0x98))->sub_14010e1b0(); } void *sub_140defb70(const Str &name, bool create, ULock *out); };
void *Self::sub_140defb70(const Str &name, bool create, ULock *out) {
    if (out)
        *out = ULock(*(Mutex *)((char *)this + 0xa0));
    Str a(*(Str *)((char *)this + 0xd0));
    Str b(name);
    void *r = find(conn(), a);
    if (!r && create) {
        add(conn(), a);
        r = find(conn(), a);
    }
    return r;
}
