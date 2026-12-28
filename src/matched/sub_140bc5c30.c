extern "C" {
extern char g_141179710[];
struct sub_140bdba10 { char data[0x10]; ~sub_140bdba10(); };
void sub_140175470(void *, unsigned __int64);
struct Object {
    void *table;
    void *extra;
    sub_140bdba10 member;
    ~Object() {
        table = g_141179710;
    }
};
void *sub_140bc5c30(Object *p, unsigned flags) {
    p->~Object();
    if (flags & 1)
        sub_140175470(p, 0x30);
    return p;
}
}
