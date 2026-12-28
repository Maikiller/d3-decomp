struct S{char p[0x1135c]; float a, b, c;};
static __forceinline int bad(float f){ return (*(volatile unsigned*)&f & 0x7f800000) == 0x7f800000; }
int sub_140c7ff10(struct S* s, float x, float y, float z){ if(bad(x) || bad(y) || bad(z)) return 0x1d; if(x >= 0.0f && y > 0.0f && z >= 0.0f){ s->c = x; s->a = y; s->b = z; return 0; } return 0x1f; }
