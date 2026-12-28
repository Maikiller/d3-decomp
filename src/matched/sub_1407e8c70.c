int F(void*);
struct S{ virtual void a0();virtual void a1();virtual void a2();virtual void a3();virtual void a4();virtual void a5(); };
typedef void (*f1)(void*); typedef void (*f2)(void*,int);
int g(char*o){
  int r=F(o); if(!r) return r;
  (*(f1*)(*(char**)o+0x28))(o);
  *(int*)(o+0x38)=10;
  (*(f2*)(*(char**)o+0x110))(o,1);
  return 1;
}
