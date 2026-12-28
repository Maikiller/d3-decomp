__declspec(dllimport) __declspec(noreturn) void F(void); void g(void*,unsigned long long);
void f(void*u,void*p,unsigned long long n){unsigned long long b=n*32; if(b>=0x1000){void*r=((void**)p)[-1]; unsigned long long s=(unsigned long long)p-(unsigned long long)r; b+=0x27; if(s<8||s>0x27) F(); p=r;} g(p,b);}
