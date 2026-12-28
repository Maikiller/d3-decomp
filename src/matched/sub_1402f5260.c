struct M { ~M(); char c; };
#pragma code_seg(".aux")
struct T { M m; char q[0x2d7]; __forceinline ~T() {} };
#pragma code_seg()
void sub_1402f5260(T *first, T *last) { for (; first != last; ++first) first->~T(); }
