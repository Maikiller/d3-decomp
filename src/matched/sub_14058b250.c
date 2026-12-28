extern void *D[], *E[], *K[], *M[];
#pragma code_seg(".aux")
struct Z { ~Z(); };
struct B { void *vt; ~B(); };
struct S : B { ~S(); };
#pragma code_seg()
S::~S() { vt = D; }
