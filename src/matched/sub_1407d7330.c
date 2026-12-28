int F(int,int,int); void G(int,int,int,const char*,void*,void*);
extern const char g1[];
void f(void*a, void**b, void**c){ if(F(5,3,0)) G(5,3,0,g1,*b,*c); }
