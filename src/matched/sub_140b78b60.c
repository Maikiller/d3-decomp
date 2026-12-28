struct S { ~S(); void *p; };
struct C { S sub_140b77ab0(); S f(); };
S C::f() { return sub_140b77ab0(); }
