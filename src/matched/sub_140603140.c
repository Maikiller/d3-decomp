struct M { ~M(); char c; };
#pragma code_seg(".aux")
struct W { M m; __forceinline ~W() {} };
struct T { char p[0x8]; W w; char q[0x78 - 0x9]; __forceinline ~T() {} };
#pragma code_seg()
void sub_140603140(T *first, T *last) { for (; first != last; ++first) first->~T(); }
