extern "C" void sub_140175be0(void *);
extern "C" void sub_140175470(void *, unsigned __int64);
struct Member {
    void *data;
    __int64 count, capacity, extra;
    ~Member() {
        if (capacity >= 0) {
            sub_140175be0(data);
            data = 0;
        }
    }
};
struct Owner {
    void *vtable;
    Member member;
    ~Owner() {}
    void operator delete(void *p, unsigned __int64 size) { sub_140175470(p, size); }
};
extern "C" Owner *g_14166eff8;
extern "C" void sub_14031eca0() {
    delete g_14166eff8;
    g_14166eff8 = 0;
}
