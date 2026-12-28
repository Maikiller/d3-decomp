/* flags: /O2 /TP /GS- /EHsc */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
struct V { virtual void f0();virtual void f1();virtual void f2();virtual void f3();virtual void f4();virtual void f5();virtual void f6();virtual void f7();virtual void f8();virtual void f9(int); };
extern char g[]; extern V *a(void*);
void sub_140404790(void){ a(g)->f9(1); }
