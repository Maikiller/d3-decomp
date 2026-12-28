void sub_140175be0(void*);
struct F{ void (**vt)(void*,void*,int); void* st; ~F(){ (*vt)(&st,0,0); } };
struct S{ void* p; void* n; __int64 cap; ~S(){ if(cap>=0) sub_140175be0(p); } };
struct sub_140e02da0{ void* a; F f; char c[0x10]; S s; ~sub_140e02da0(); };
sub_140e02da0::~sub_140e02da0(){}
