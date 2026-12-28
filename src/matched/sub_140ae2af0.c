typedef struct{unsigned char c[16];}S;
extern S*sub_140af5230(void*,S*,void*);
unsigned char sub_140ae2af0(void*p,void*q){ S s; return sub_140af5230(p,&s,q)->c[8]; }
