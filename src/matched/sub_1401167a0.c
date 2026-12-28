typedef struct{void*a;unsigned h[5];}S; void f(S*s){s->a=0;s->h[0]=0x67452301;s->h[1]=0xefcdab89;s->h[2]=0x98badcfe;s->h[3]=0x10325476;s->h[4]=0xc3d2e1f0;}
