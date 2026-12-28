// flags: /O2 /TP /GS-
extern "C" void a(); extern "C" void b(); extern "C" void c();
extern "C" void sub_140455c80(int x,int y){ if(!y && x==2){ a(); b(); c(); } }
