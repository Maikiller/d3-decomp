struct R { char pad[0xb8]; float v; };
struct S { char pad[0xa08]; void* m; };
extern S* G;
R* F(void*, unsigned short);
void f(unsigned short id, float v){ F(G->m, id)->v = v; }
