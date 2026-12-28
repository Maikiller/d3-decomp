typedef void (*F)(void*,unsigned int);
typedef struct { char a[0x20]; F fn; char b[0x14ec]; unsigned int x; } G;
extern G* qword_14146dcc0;
extern void sub_140175eb0(void*,unsigned int);
void sub_140176250(void* a){ G* g=qword_14146dcc0; F f=g->fn; if(!f) f=sub_140175eb0; f(a,g->x); }
