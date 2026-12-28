struct R;
extern "C" void sub_140b1ccd0(R *, int);
struct R { __forceinline R(int a) { sub_140b1ccd0(this, a); } ~R(); char d[0x10]; };
struct O { R sub_140ad80f0(int a); };
R O::sub_140ad80f0(int a) { return R(a); }
