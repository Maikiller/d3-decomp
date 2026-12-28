typedef unsigned __int64 u64;
typedef void (*FN)(void *, int, u64);
#pragma code_seg(".aux")
struct M { FN *vt; char d[0x10]; __forceinline ~M() { (*vt)(d, 0, 0); } };
struct S { char pad[0x10]; M m; };
#pragma code_seg()
extern "C" void sub_140b304c0(S *b, S *e)
{
    for (; b != e; ++b) b->~S();
}
