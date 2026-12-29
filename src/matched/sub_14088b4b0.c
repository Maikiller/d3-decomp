extern "C" char g_1410d7898[];
extern "C" void sub_14056ae80(void *), sub_14071ec60(void *), sub_140af6cf0(void *);
struct sub_140af5fe0 { void *vt; ~sub_140af5fe0(); };
struct M0 { char d[0x18 - 0x8]; ~M0() { sub_140af6cf0(this); } };
struct M1 { char d[0x38 - 0x18]; ~M1() { sub_14056ae80(this); } };
struct M2 { char d[0x10]; ~M2() { sub_14071ec60(this); } };
struct sub_14088b4b0 : sub_140af5fe0 {
    M0 m0;
    M1 m1;
    M2 m2;
    ~sub_14088b4b0();
};
sub_14088b4b0::~sub_14088b4b0() {
    vt = g_1410d7898;
}
