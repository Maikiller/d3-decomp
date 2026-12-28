struct S{char p[8];unsigned n;unsigned char*d;};
__forceinline int bit(const unsigned char&c){return c&0x80;}
extern "C" unsigned char sub_140d759c0(S*s,unsigned i){ return i<s->n ? (unsigned char)bit(s->d[i]) : 0; }
