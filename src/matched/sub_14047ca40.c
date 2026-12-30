extern "C" void sub_14020b7b0(void *);
struct Cleanup { char data[0x20]; ~Cleanup() { sub_14020b7b0(this); } };
struct Data { Cleanup member; __forceinline ~Data() {} };
struct Value { Data payload; __forceinline ~Value() {} };
extern "C" void sub_140520690(void *,int,const Value &,int);
struct Owner { void *obj; void sub_14047ca40(Value data,int n); };
void Owner::sub_14047ca40(Value data,int n) { if (n) sub_140520690(obj,n,data,0); }
