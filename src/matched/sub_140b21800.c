/* adjustor thunk this-8 (heranca multipla); compilar com /TP */
struct A { A(); virtual void vfn(); };
struct B { B(); virtual void vfn(); };
struct C : A, B { C(); virtual void vfn(); };
#pragma code_seg(".ctor")
C::C() {}
#pragma code_seg()
