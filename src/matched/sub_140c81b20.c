struct E{unsigned v; char p[0xbc];};
struct S{char p0[8]; char f; char p1[0x69b]; unsigned a; char p2[0x11400]; struct E e[8];};
int sub_140c81b20(char* s, int i, unsigned* o){ unsigned* p; if(o){ if(!i) p = (unsigned*)(s + 0x6a4); else { if(!s[8]) return 0x43; if((unsigned)(i - 1) > 7) return 0x1f; p = (unsigned*)(s + 0x11aa8 + (i - 1) * 0xc0i64); } *o = *p; return 0; } return 0x1f; }
