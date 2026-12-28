struct Obj { float Get(); };
struct Mgr { Obj* Find(int,int); void Rel(Obj**) throw(); };
extern Mgr* g1;
#pragma code_seg(".text$y")
struct H { Obj* p; H(Obj* o):p(o){} ~H(){ Obj* t=p; g1->Rel(&t); } };
#pragma code_seg()
float f(int id){
  if(id!=-1){
    H h(g1->Find(id,0));
    return h.p->Get();
  }
  return 0.0f;
}
