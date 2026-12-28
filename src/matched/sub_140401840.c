typedef struct T{float m[8]; double d;} T;
typedef struct S{T t; } S;
typedef struct G1{char p[0x20]; T t;} G1;
extern G1* g1;
extern unsigned char F(int);
extern void H(int);
void f(T* s){ H(F(*(int*)((char*)s+0x20))); g1->t=*s; }
