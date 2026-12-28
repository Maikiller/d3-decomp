// flags: /O2 /GS- /TP
extern "C" {
struct T{int a;}; int c1(); void c2(T*); void c3(T*,int); void sub_140401500(int x){ if(c1()){ T t; c2(&t); c3(&t,0); } }
}
