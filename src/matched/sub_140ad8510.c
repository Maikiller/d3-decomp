struct R;
extern "C" void sub_140b1cd50(R *, int);
struct R { __forceinline R(int a) { sub_140b1cd50(this, a); } ~R(); char d[0x10]; };
struct O { R sub_140ad8510(int a); };
R O::sub_140ad8510(int a) { return R(a); }
