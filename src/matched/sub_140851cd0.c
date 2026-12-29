extern "C" void sub_14071ec60(void *), sub_140af6cf0(void *), sub_140af5fe0(void *);
extern "C" char g_1410c80a0;
struct Base {
    void *table;
    ~Base() { sub_140af5fe0(this); }
};
struct M1 { char d[0x18]; ~M1() { sub_140af6cf0(this); } };
struct M2 { char d[8]; ~M2() { sub_14071ec60(this); } };
struct Obj : Base {
    M1 a;
    M2 b;
    ~Obj() { table = &g_1410c80a0; }
};
extern "C" void sub_140851cd0(Obj *p) {
    p->~Obj();
}
