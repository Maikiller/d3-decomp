extern void *D[], *E[], *K[], *M[];
#pragma code_seg(".aux")
struct Z { ~Z(); };
struct S : Z { void *vt; void *a,*b,*c; int d; S(); };
#pragma code_seg()
S::S() { vt = D; a = 0; b = 0; c = 0; d = -1; }
