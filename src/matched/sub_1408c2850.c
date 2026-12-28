typedef unsigned long long u64; u64 g(unsigned); struct S{char p[0x18]; unsigned n;}; u64 f(S*s){return g(s->n&0xffffff);}
