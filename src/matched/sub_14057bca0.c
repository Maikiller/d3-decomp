extern void *D[], *E[], *K[], *M[];
#define V(p,o) (*(void* volatile*)((char*)(p)+(o)))
void f(void*p){void* volatile q=p; V(p,0)=D; V(p,8)=E; V(p,8)=K; V(p,0)=M;}
