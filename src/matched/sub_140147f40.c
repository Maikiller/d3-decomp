extern "C" {
extern char g_140fca438[];
struct sub_140147700 { char data[0x10]; ~sub_140147700(); };
void sub_140175470(void *, unsigned __int64);
struct Object {
    void *table;
    void *extra;
    sub_140147700 member;
    ~Object() {
        table = g_140fca438;
    }
};
void *sub_140147f40(Object *p, unsigned flags) {
    p->~Object();
    if (flags & 1)
        sub_140175470(p, 0x20);
    return p;
}
}
