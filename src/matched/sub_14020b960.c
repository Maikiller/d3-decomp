// sub_14020b960
void sub_14017db80(void*);
#pragma code_seg(".aux")
struct M{ char p[0x18]; char f; __forceinline ~M() noexcept(false) { if(f) sub_14017db80(this); } };
#pragma code_seg()
struct sub_14020b960{ M m; ~sub_14020b960() noexcept(false); };
sub_14020b960::~sub_14020b960() noexcept(false) {}
