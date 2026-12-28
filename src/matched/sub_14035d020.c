typedef struct L{char p[0x30]; int x; char q[0x1c];} L;
typedef struct A{int p0,p1,id; int p[8]; int k;} A;
extern void* g1;
extern void F(L*, void*);
extern void G(L*, int);
extern void H(int, int);
void f(char* s){
  L l;
  if(g1){
    F(&l,s);
    if(*(int*)(s+0x2c)) G(&l,*(int*)(s+8));
    else H(*(int*)(s+8), l.x);
  }
}
