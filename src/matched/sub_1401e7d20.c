void sub_1401e8640(void *); void sub_14017fc20(void *); extern void *V[];
struct B { void *vt; ~B(); };
#pragma code_seg(".aux")
struct N { char c[8]; __forceinline ~N() { sub_14017fc20(this); } };
struct M { N n; __forceinline ~M() {} };
#pragma code_seg()
struct S : B { char p[0x478]; int a; int pad; M m; ~S(); };
S::~S()
{
    vt = V;
    if (a) a = 0;
    sub_1401e8640(this);
}
