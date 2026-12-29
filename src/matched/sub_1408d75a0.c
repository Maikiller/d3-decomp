extern "C" void sub_14056ae80(void *), sub_140af6cf0(void *), sub_140af5fe0(void *);
extern "C" char g_14111b330;
struct Base {
    void *table;
    ~Base() { sub_140af5fe0(this); }
};
struct M1 { char d[0x18]; ~M1() { sub_140af6cf0(this); } };
struct M2 { char d[8]; ~M2() { sub_14056ae80(this); } };
struct Obj : Base {
    M1 a;
    M2 b;
    ~Obj() { table = &g_14111b330; }
};
extern "C" void sub_1408d75a0(Obj *p) {
    p->~Obj();
}
