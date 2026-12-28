extern char g1,g2;
extern void F(void);
extern char* G(void*);
extern void H(void*,int);
extern void I(int);
extern void J(void);
extern char* K(void);
void f(void){
  F();
  if(!(G(&g1)[0x18]&4)){ H(&g2,1); I(1); }
  J();
  *(int*)(K()+0xe4ac)=0;
}
