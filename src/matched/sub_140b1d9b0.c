typedef struct{unsigned char c[16];}S;
extern S*sub_140b1f0a0(void*,S*,void*);
unsigned char sub_140b1d9b0(void*p,void*q){ S s; return sub_140b1f0a0(p,&s,q)->c[8]; }
