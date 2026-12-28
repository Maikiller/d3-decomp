typedef struct{void*a,*b;int c;}S;
typedef void(*F)(void*,volatile S*,int);
void sub_14061fcf0(void*o){ volatile S s; s.a=0; s.b=0; s.c=0; (*(F**)o)[30](o,&s,0); }
