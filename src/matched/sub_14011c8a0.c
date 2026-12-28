int*g(void); int f(void){return *g();}
void*f2(void){return ((void**)g())[1];}
