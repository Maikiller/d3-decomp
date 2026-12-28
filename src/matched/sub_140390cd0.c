int A(void); int B(void); void F(int,int);
void f(char*p,int m){if(!A()||!B()) m=1; F(m,0); *(int*)(p+0x220)=m;}
