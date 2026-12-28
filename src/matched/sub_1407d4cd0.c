// flags: /O2 /TP /GS-
struct X{ char p[0x10c]; int v; }; extern "C" int g(); extern "C" X* h();
extern "C" int sub_1407d4cd0(){ if(g()) return h()->v; return 0; }
