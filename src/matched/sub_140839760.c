typedef struct{float f[4];}S;
extern void sub_1408398f0(void*,void*,void*,S*);
float sub_140839760(void*p,void*q,void*r){ S o; sub_1408398f0(p,q,r,&o); return o.f[2]; }
