struct R { char d[8]; R(const R &); ~R(); };
struct I { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual R get(); };
struct C { char pad[0x58]; I *impl; R sub_140a77880(); };
R C::sub_140a77880() { return impl->get(); }
