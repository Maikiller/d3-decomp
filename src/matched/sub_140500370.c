// flags: /O2 /TP /GS-
extern "C" float g(); extern "C" const float k;
extern "C" float sub_140500370(){ float x=g(); return x*k*2.0f+x; }
