struct V { float x,y,z; int w; };
struct S { virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();
virtual V Get();
  char pad[0x24]; unsigned flags; char pad2[0x54]; float x,y,z; int w; };
extern int F(S*);
void f(S* s){
  if(F(s)){
    s->flags|=8;
    V v=s->Get();
    s->x=v.x; s->y=v.y; s->z=v.z; s->w=v.w;
  }
}
