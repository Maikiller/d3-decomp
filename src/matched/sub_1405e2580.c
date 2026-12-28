extern "C" void sub_140175be0(void*);
struct B { ~B(); };
struct S : B { char p[0x40]; ~S(); };
S::~S(){ if (*(__int64*)((char*)this+0x40) >= 0) sub_140175be0(*(void**)((char*)this+0x30)); }
