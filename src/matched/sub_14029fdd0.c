struct M { ~M(); char c; };
#pragma code_seg(".aux")
struct T { char p[0x98]; M m; char q[0xdf]; __forceinline ~T() {} };
#pragma code_seg()
void sub_14029fdd0(T *first, T *last) { for (; first != last; ++first) first->~T(); }
