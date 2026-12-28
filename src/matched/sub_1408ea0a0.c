// flags: /O2 /TP /GS-
struct S{ char p[0x10]; unsigned char f; char q[7]; char m; }; extern "C" char g(void*);
extern "C" bool sub_1408ea0a0(S* s){ if(s->f&0x1) return g((char*)s+0x28)!=0; return false; }
