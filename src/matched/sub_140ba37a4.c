/* adjustor thunk this-88 (heranca multipla); compilar com /TP */
struct A { A(); virtual void vfn(); char pad[80]; };
struct B { B(); virtual void vfn(); };
struct C : A, B { C(); virtual void vfn(); };
#pragma code_seg(".ctor")
C::C() {}
#pragma code_seg()
