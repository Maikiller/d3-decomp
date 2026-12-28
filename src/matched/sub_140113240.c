extern void*D; void g1(void); void g2(void*); void g3(void); void f(void){if(D){g1(); g2(D); D=0;} g3();}
