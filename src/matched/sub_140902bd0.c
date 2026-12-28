// flags: /O2 /TP /GS-
struct O{ virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); }; extern "C" O* go;
extern "C" bool sub_140902bd0(){ if(go){ go->v6(); return true; } return false; }
