extern "C" char g_1410def78[];
extern "C" void sub_14071ec60(void *), sub_140af6cf0(void *), sub_1408285f0(void *);
struct sub_140af5fe0 { void *vt; ~sub_140af5fe0(); };
struct M0 { char d[0x18 - 0x8]; ~M0() { sub_140af6cf0(this); } };
struct M1 { char d[0x28 - 0x18]; ~M1() { sub_14071ec60(this); } };
struct M2 { char d[0x10]; ~M2() { sub_14071ec60(this); } };
struct sub_1408bde30 : sub_140af5fe0 {
    M0 m0;
    M1 m1;
    M2 m2;
    ~sub_1408bde30();
};
sub_1408bde30::~sub_1408bde30() {
    vt = g_1410def78;
    sub_1408285f0(this);
}
