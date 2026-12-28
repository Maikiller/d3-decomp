struct S{char p[0x13c]; float v[4];};
int sub_140c88220(struct S* s, unsigned i, float v){ if((*(volatile unsigned*)&v & 0x7f800000) == 0x7f800000) return 0x1d; if(i <= 3){ s->v[(int)i] = v; return 0; } return 0x3b; }
