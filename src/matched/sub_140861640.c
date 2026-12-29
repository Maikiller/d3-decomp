extern "C" char g_1410c9948[];
extern "C" void sub_14056ae80(void *), sub_14071ec60(void *), sub_140af6cf0(void *), sub_14086a510(void *);
struct sub_140af5fe0 { void *vt; ~sub_140af5fe0(); };
struct M0 { char d[0x40 - 0x8]; ~M0() { sub_140af6cf0(this); } };
struct M1 { char d[0x58 - 0x40]; ~M1() { sub_14071ec60(this); } };
struct M2 { char d[0x78 - 0x58]; ~M2() { sub_14056ae80(this); } };
struct M3 { char d[0xa0 - 0x78]; ~M3() { sub_14071ec60(this); } };
struct M4 { char d[0x10]; ~M4() { sub_14071ec60(this); } };
struct sub_140861640 : sub_140af5fe0 {
    M0 m0;
    M1 m1;
    M2 m2;
    M3 m3;
    M4 m4;
    ~sub_140861640();
};
sub_140861640::~sub_140861640() {
    vt = g_1410c9948;
    sub_14086a510(this);
}
