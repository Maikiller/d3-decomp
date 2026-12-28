typedef void (*FN)(void*, int, int);
int F(int);
void f(void*, void* o, int c, int d){ int cc = c, dd = d; void* oo = o; FN fn = (*(FN**)oo)[20]; int k = F(cc); fn(oo, k, dd); }
