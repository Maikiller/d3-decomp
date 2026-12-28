struct T { void f(void* b, void* c, void* d); };
char* sub_1405db520(void);
T* sub_140661f60(void* p);
extern "C" void sub_140662ec0(void* unused, void* b, void* c, void* d)
{
    sub_140661f60(*(void**)(sub_1405db520() + 0x430))->f(b, c, d);
}
