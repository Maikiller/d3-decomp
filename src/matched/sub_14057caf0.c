struct S{int a,b;}; extern char G1,G2; int A(void*); void*B(void*); void C(void*,int,int,int);
#pragma code_seg(".aux")
static __forceinline void W(void*x,int c,S*d){C(x,c,d->a,d->b);}
#pragma code_seg()
void f(void*x,void*y,int c,S*d){if(A(&G1)) W(B(&G2),c,d);}
