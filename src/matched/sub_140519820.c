extern "C" void sub_140229bc0(void*); extern "C" void sub_14051a650(void*);
extern "C" char g_14105ea98;
struct B { B(){ sub_140229bc0(this); } ~B(); };
struct S : B { S(); };
S::S(){ *(void**)this=&g_14105ea98; *(__int64*)((char*)this+0xb58)=-1; sub_14051a650(this); }
