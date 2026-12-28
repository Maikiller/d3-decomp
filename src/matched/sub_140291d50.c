void sub_140175be0(void *);
#pragma code_seg(".aux")
struct M { char *q; char r[8]; __int64 n; __forceinline ~M() { if (n >= 0) { sub_140175be0(q); q = 0; } } };
struct S { char p[0x208]; M m; ~S(); };
#pragma code_seg()
S::~S() { }
