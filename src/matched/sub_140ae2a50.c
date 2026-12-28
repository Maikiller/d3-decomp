typedef struct{unsigned char c[32];}S;
extern void sub_140ae2f70(void*,S*,void*);
unsigned char sub_140ae2a50(void*p,void*q){ S s; sub_140ae2f70(p,&s,q); return s.c[0x18]; }
