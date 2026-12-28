/* flags: /O2 /TP /GS- /EHsc */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
struct V { virtual void f0();virtual void f1();virtual void f2();virtual void f3();virtual void f4();virtual void f5();virtual void f6();virtual void f7(void*); };
struct S { V ***a; void **b; };
void sub_140bfb3e0(S *p){ __try { (**p->a)->f7(*(void**)*(void**)&p->b); } __finally { } }
