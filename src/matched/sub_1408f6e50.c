#pragma code_seg(".x")
struct B{~B();}; struct R:B{void*p; __forceinline R(void*x){ I(x);} void I(void*); }; struct O{char p[16];void*x; R get();};
#pragma code_seg()
R O::get(){ R r(x); return r;} /* sub_1408f6e50 */
