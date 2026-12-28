// sub_140ab88b0
#pragma code_seg(".aux")
struct I{virtual void a();virtual void b();virtual void c();};
struct M{ I*p; __forceinline ~M(){ if(p) p->c(); } };
#pragma code_seg()
struct sub_140ab88b0{ M m; ~sub_140ab88b0(); };
sub_140ab88b0::~sub_140ab88b0(){}
