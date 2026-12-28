extern "C" void sub_1401eaff0(void*); extern "C" void sub_140516450(void*);
extern "C" char g_14105dfe0;
struct B { B(){ sub_1401eaff0(this); } ~B(); };
struct S : B { S(); };
S::S(){ *(void**)this=&g_14105dfe0; *(__int64*)((char*)this+0x9f8)=-1; sub_140516450(this); }
