extern "C" void sub_14017b820(void*, void*, __int64);
struct R { R(void* p, __int64 n){ sub_14017b820(this,p,n); } R(const R&); ~R(); char c[0x28]; };
struct S { R sub_140aaf170(); };
R S::sub_140aaf170(){ return R(*(void**)((char*)this+0x30), *(__int64*)((char*)this+0x38)); }
