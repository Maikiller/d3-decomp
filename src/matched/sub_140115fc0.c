typedef struct{char p[0x18];char*b;}S; char*f(S*s,unsigned long long*o){*o=(unsigned long long)*(unsigned*)(s->b+4)-12; return s->b+12;}
