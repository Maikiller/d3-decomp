struct K { void* p; };
extern "C" __declspec(noalias) void* sub_1401f7cd0(void*, const K&); extern "C" __declspec(noalias) void* sub_14010e1b0(void*, const K&); extern "C" void sub_140de3d40(void*, void*, void*);
struct T { void* o; void f(K x){ sub_140de3d40(o, sub_14010e1b0((char*)this+0x10,x), sub_1401f7cd0((char*)this+8,x)); } };
void sub_140de40e0(T* t, K x){ t->f(x); }
