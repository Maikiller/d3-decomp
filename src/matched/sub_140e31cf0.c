typedef unsigned __int64 u64;
extern "C" void fr(void*,int,const char*,int,const char*);
extern const char str[];
#pragma code_seg(".zz")
struct Str { char *p; char rest[8]; u64 size; u64 cap; __forceinline ~Str(){ if(cap>15) fr(p,0,str,0,str); size=0; cap=15; *(char*)&p=0; } };
struct D { void *a; Str s1; Str s2; ~D(); };
#pragma code_seg()
D::~D(){}
