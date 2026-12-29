extern "C" char g_141167e70[];
extern "C" void sub_140af6cf0(void *), sub_14056ae80(void *), sub_140ada3f0(void *);
struct sub_140af5fe0 { void *vt; ~sub_140af5fe0(); };
struct M0 { char d[0x28 - 0x8]; ~M0() { sub_140ada3f0(this); } };
struct M1 { char d[0x38 - 0x28]; ~M1() { sub_140af6cf0(this); } };
struct M2 { char d[0x10]; ~M2() { sub_14056ae80(this); } };
struct sub_140b088e0 : sub_140af5fe0 {
    M0 m0;
    M1 m1;
    M2 m2;
    ~sub_140b088e0();
};
sub_140b088e0::~sub_140b088e0() {
    vt = g_141167e70;
}
