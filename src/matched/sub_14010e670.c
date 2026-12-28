// flags: /O2 /TP /GS-
struct X{int a; int b;}; extern "C" int g(); extern "C" X* h(); extern "C" void j();
extern "C" void sub_14010e670(){ if(g() && !h()->b) j(); }
