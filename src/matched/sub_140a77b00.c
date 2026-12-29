struct S { void *p; S(); S(const S &); S(S &&); ~S(); };
struct I { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual S get(); };
struct sub_140a77b00 { char pad[0x58]; I *obj; S f(); };
S sub_140a77b00::f() { return obj->get(); }
