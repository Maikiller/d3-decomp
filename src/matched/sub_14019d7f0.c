// flags: /O2 /TP /GS-
struct S{ int a; char p[0xc]; int b; }; extern "C" void g();
extern "C" int sub_14019d7f0(void* c,S* s){ if(s->a==1 && s->b==0){ g(); return 1; } return 0; }
