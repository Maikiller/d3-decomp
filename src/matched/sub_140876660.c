extern "C" char g_1410cc0e0[];
extern "C" void sub_14056ae80(void *), sub_14071ec60(void *), sub_140af6cf0(void *), sub_14087c0e0(void *);
struct sub_140af5fe0 { void *vt; ~sub_140af5fe0(); };
struct M0 { char d[0x50 - 0x8]; ~M0() { sub_140af6cf0(this); } };
struct M1 { char d[0x80 - 0x50]; ~M1() { sub_14056ae80(this); } };
struct M2 { char d[0xb0 - 0x80]; ~M2() { sub_14056ae80(this); } };
struct M3 { char d[0x10]; ~M3() { sub_14071ec60(this); } };
struct sub_140876660 : sub_140af5fe0 {
    M0 m0;
    M1 m1;
    M2 m2;
    M3 m3;
    ~sub_140876660();
};
sub_140876660::~sub_140876660() {
    vt = g_1410cc0e0;
    sub_14087c0e0(this);
}
