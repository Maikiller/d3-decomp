int A(int,int,int); void B(int,int,int,const char*,void*,void*);
void f(void*u,void**a,void**b){if(A(2,3,0)) B(2,3,0,"x",*a,*b);}
