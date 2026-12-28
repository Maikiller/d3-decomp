void g(int,void*,int); char _InterlockedAnd8(volatile char*,char);
#pragma intrinsic(_InterlockedAnd8)
void f(void*a,int b,int c){g(c,a,b);}
typedef struct{char*p;}S; void f2(S*s,int i){_InterlockedAnd8(s->p+((long long)i>>3),(char)~(1<<(i&7)));}
