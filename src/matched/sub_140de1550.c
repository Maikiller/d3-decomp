struct K { void* p; };
extern "C" __declspec(noalias) void* sub_1401f7cd0(void*, const K&); extern "C" __declspec(noalias) void* sub_14010e1b0(void*, const K&); extern "C" void sub_14056a390(void*, void*, void*);
struct T { void* o; void f(K x){ sub_14056a390(o, sub_14010e1b0((char*)this+0x10,x), sub_1401f7cd0((char*)this+8,x)); } };
void sub_140de1550(T* t, K x){ t->f(x); }
