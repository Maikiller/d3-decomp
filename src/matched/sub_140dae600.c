typedef unsigned char u8;typedef struct{u8 a,b,c,d[8];}R;
u8*sub_140dae600(u8*t,unsigned c){unsigned lo=0;unsigned hi=(((t[0]<<8|t[1])<<8|t[2])<<8)|t[3];R*b=(R*)(t+4);
 if(hi)do{unsigned m=(hi+lo)>>1;R*e=(R*)((u8*)b+m*11);unsigned s=(((e->a<<8|e->b)<<8)|e->c);if(c<s)hi=m;else if(c>s)lo=m+1;else return e->d;}while(lo<hi);return 0;}
