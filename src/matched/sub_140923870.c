struct M { ~M(); char c; };
#pragma code_seg(".aux")
struct T { char p[0x8]; M m; char q[0xe0 - 0x9]; __forceinline ~T() {} };
#pragma code_seg()
void sub_140923870(T *first, T *last) { for (; first != last; ++first) first->~T(); }
