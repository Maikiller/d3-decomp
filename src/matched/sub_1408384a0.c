typedef struct{float f[4];}S;
extern void sub_140839870(void*,S*);
float sub_1408384a0(void*p){ S s; sub_140839870(p,&s); return s.f[2]; }
