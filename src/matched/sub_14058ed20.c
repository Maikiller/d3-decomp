// flags: /O2 /TP /GS-
extern "C" bool gb; extern "C" int gi; extern "C" void g();
extern "C" int sub_14058ed20(){ if(!gb) return 0; g(); return gi; }
