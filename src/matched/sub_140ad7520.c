struct S { ~S(); void *p; };
struct C { S sub_140ad8340(); S f(); };
S C::f() { return sub_140ad8340(); }
