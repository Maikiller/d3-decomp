struct S { ~S(); void *p; };
struct C { S sub_140b77340(); S f(); };
S C::f() { return sub_140b77340(); }
