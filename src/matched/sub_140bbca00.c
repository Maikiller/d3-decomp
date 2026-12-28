typedef struct { char d[48]; } E;
typedef struct { char p0[8]; E *base; char p1[20]; unsigned int idx; } S;
E *sub_140bbca00(S *s){ return &s->base[s->idx]; }
