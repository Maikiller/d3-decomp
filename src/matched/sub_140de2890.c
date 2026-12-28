struct S { ~S(); void *p; };
struct C { S sub_140de2490(); S f(); };
S C::f() { return sub_140de2490(); }
