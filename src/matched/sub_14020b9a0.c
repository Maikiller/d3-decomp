// sub_14020b9a0
void sub_14017db80(void*);
#pragma code_seg(".aux")
struct M{ char p[0x18]; char f; __forceinline ~M() noexcept(false) { if(f) sub_14017db80(this); } };
#pragma code_seg()
struct sub_14020b9a0{ M m; ~sub_14020b9a0() noexcept(false); };
sub_14020b9a0::~sub_14020b9a0() noexcept(false) {}
