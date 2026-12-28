extern char g1;
extern void F(void);
extern char* G(void);
extern void H(void*,int);
extern void I(void);
void f(void){ char* p; F(); p=G(); H(&g1,1); I(); *(int*)(p+0xe4ac)=0; }
