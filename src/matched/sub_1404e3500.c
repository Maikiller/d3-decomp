struct O { char pad[0x244]; unsigned fl; char pad2[0x60]; char sub;
  __forceinline void Set(unsigned m, bool on){ if(on) fl|=m; else fl&=~m; } };
struct S { char pad[0x2c]; unsigned flags; char pad1[0x1a8]; int id; };
struct G { char pad[0xa20]; void* m; };
extern struct G* g1;
extern int g2, D;
extern struct O* F(void*, int);
extern void H(void*);
int f(struct S* s){
  if(s->flags & 0x400000){
    int id=s->id;
    if(id!=-1){
      void* m=g1->m;
      if(m){
        struct O* o=F(m, id==g2 ? D : id);
        if(o){ o->Set(0x10,true); o->Set(0x40,false); H(&o->sub); }
      }
    }
  }
  return 1;
}
