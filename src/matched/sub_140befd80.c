/* flags: /O2 /TP /GS- /EHsc | target = the destructor/constructor of A, which is sub_140befd80 */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
extern void a(void*); struct A { void *p; bool b; A(void*); };
A::A(void *q):p(q),b(true){ a(q); }
