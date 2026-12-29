extern "C" char g_1410c6248[];
extern "C" void sub_14056ae80(void *), sub_14071ec60(void *), sub_140af6cf0(void *), sub_14084ee10(void *);
struct sub_140af5fe0 { void *vt; ~sub_140af5fe0(); };
struct M0 { char d[0x20 - 0x8]; ~M0() { sub_140af6cf0(this); } };
struct M1 { char d[0x50 - 0x20]; ~M1() { sub_14056ae80(this); } };
struct M2 { char d[0x68 - 0x50]; ~M2() { sub_14056ae80(this); } };
struct M3 { char d[0x10]; ~M3() { sub_14071ec60(this); } };
struct sub_1408432a0 : sub_140af5fe0 {
    M0 m0;
    M1 m1;
    M2 m2;
    M3 m3;
    ~sub_1408432a0();
};
sub_1408432a0::~sub_1408432a0() {
    vt = g_1410c6248;
    sub_14084ee10(this);
}
