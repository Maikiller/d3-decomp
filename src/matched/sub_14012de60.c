typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef __int64 i64; typedef unsigned __int64 u64;
extern "C" void sub_140175470(void*) throw();
struct N { void* p; __forceinline ~N(){ sub_140175470(p);} };
struct A { char q[8]; N n; ~A(); }; A::~A(){}