extern void *D[];
void f(void*, int);
struct B { void *vt; ~B(); };
struct S : B { ~S(); };
S::~S() { vt = D; f((char*)this + 0xc80, 1); f((char*)this + 0xa78, 1); }
