typedef unsigned long long u64; u64 g1(void*); void g2(void*,u64,u64);
void f(char*s,u64*o){u64 r=g1(*(void**)(s+0x20)); *o=r-0x18; g2(*(void**)(s+0x20),0x18,*o);}
