typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
typedef struct { char p[0x1a0-0x1c]; int v; char p2[0x18]; } A;
typedef struct { char p[0x4c]; int v; char p2[8]; } B;
typedef struct { char p[0x90]; int v; char p2[0x3c]; } C;
typedef struct { char p0[0x250]; A *a; char p1[8]; int na; char p2[0x4c]; B *b; char p3[8]; int nb; char p4[0x4c]; C *c; char p5[8]; int nc; } S;
#ifdef __cplusplus
extern "C"
#endif
void sub_140e47d90(S *s){
  int i, j, k;
  for (i = 0; i < s->na; i++) s->a[i].v = 0;
  for (j = 0; j < s->nb; j++) s->b[j].v = 0;
  for (k = 0; k < s->nc; k++) s->c[k].v = 0;
}
