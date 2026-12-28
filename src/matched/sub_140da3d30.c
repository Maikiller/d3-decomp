typedef struct{unsigned n;int pad;unsigned char*p;char q[8];}R; typedef struct{char p[8];R*r;}S;
#pragma code_seg(".h")
static __forceinline const unsigned&mn(const unsigned&x,const unsigned&y){return x<y?x:y;}
#pragma code_seg()
extern "C" int sub_140da3d30(S*s,int i,int j){R*a=&s->r[i],*b=&s->r[j];unsigned char*pa=a->p,*pb=b->p;unsigned n=mn(a->n,b->n);
 while(n>=8){if(*pa&*pb)return 1;pa++;pb++;n-=8;}
 if(!n)return 0;return *pa&*pb&~(0xff>>n);}
