struct M { ~M(); char c; };
#pragma code_seg(".aux")
struct T { char p[0x8]; M m; char q[0x17]; __forceinline ~T() {} };
#pragma code_seg()
void sub_14027eb70(T *first, T *last) { for (; first != last; ++first) first->~T(); }
