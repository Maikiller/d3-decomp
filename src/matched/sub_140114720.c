void d(void*,unsigned long long); typedef struct{void*a,*b,*c;char d;}S;
void f(S*s){if(s->d) d(s->b,1);}
