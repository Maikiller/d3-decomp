// flags: /O2 /TP /GS-
struct X{char a,b,f;}; struct O{ virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void va(); virtual void vb(); virtual void vc(); virtual void vd(); virtual void ve(); virtual void vf(); }; extern "C" X* g(); extern "C" O* go;
extern "C" void sub_14018e310(){ if(!(g()->f&2)) go->vf(); }
