// flags: /O2 /TP /GS-
struct S{ char p[0x90]; int k; }; extern "C" int g(int);
extern "C" int sub_1407d7b60(S* s){ return s->k==g(0x3f3); }
