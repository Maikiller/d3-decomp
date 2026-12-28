typedef struct B{char p[0x48]; void* o;} B;
extern char* g1;
extern void F(void*, float);
extern void G(void*, float);
void f(float a, float b){ B* r=*(B**)(g1+0xa68); if(r){ F(r->o,a); G(r->o,b);} }
