extern "C" void sub_140175be0(void*);
struct B { ~B(); };
struct S : B { char p[0x18]; ~S(); };
S::~S(){ if (*(__int64*)((char*)this+0x18) >= 0) sub_140175be0(*(void**)((char*)this+0x8)); }
