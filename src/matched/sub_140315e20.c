extern unsigned __int64 *g;
struct T { unsigned __int64 q; int b; };
void f(void){unsigned __int64 *p=g; if(p){volatile T t; t.q=~0ui64; *(double*)p=*(double*)&t.q; *(int*)(p+1)=-1;}}
