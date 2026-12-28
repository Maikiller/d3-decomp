// flags: /O2 /TP /GS-
extern "C" int g(); extern "C" int h();
extern "C" int sub_14071bdd0(){ if(g()>0x190) goto z; switch(h()){ case 1: return 1; } z: return 0; }
