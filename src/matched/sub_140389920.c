struct D;
struct D{virtual void S(void*);};
struct E{char p[0x228]; char*o; char q[0x238-0x230];};
struct H{char p[0x20]; char*arr;};
void f(char*t,H*h,int i){char*o=*(char**)(h->arr+i*0x238LL+0x228); void*x=*(void**)(o+0x690);
if(x){*(void**)(t+0x5f8)=*(void**)(o+0x110); if(x!=*(void**)(t+0x5a0)){*(void**)(t+0x5a0)=x; void**d=*(void***)(t+0x4c8); ((void(*)(void*,void*))(*(void***)d)[0x358/8])(d,x);}}}
