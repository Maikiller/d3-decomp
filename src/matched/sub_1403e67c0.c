// flags: /O2 /GS- /TP
struct T{ virtual void f0();virtual void f1();virtual void f2();virtual void f3();virtual void f4();virtual void f5();virtual void f6();virtual void f7();virtual void f8();virtual void f9(int); }; T* c1(const char*); extern const char s1[];
extern "C" void sub_1403e67c0(char* p){ *(int*)(p+8)=0; c1(s1)->f9(0); }
