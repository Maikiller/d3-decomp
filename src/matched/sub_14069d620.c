typedef struct{void*a,*b;}S;
typedef void*(*F)(void*,S*,void*);
unsigned char sub_1406e81e0(void*,void*);
int sub_14069d620(void*o,void*b,void*c){ S s; return sub_1406e81e0(c,(*(F**)o)[2](o,&s,b)); }
