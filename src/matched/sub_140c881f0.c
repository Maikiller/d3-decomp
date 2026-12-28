typedef struct { char p[0x34]; float f; } S;
__forceinline int isn(float v){ unsigned int u=*(unsigned int*)&v; if((u&0x7f800000)!=0x7f800000) return 0; if(!(u&0x7fffff)) return 0; return 1; }
int f(S *s, float v){ if(isn(v)) return 0x1d; s->f = v>0.0f?v:0.0f; return 0; }
