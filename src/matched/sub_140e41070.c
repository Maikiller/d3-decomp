typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
typedef struct { int key; int next; int x; } R;
typedef struct { char p[0xa0]; R r[2]; char p1[0xa]; char f; char p2[0xd]; } E;
typedef struct { char p[0x310]; E *e; } S;
typedef struct { int k; u8 fl; } A;
typedef struct { char p[0x15c]; int i; } H;
char sub_140e41070(S *s, u8 *a, A *b){
  int i;
  if ((a[4] & 7) && (b->fl & 7)) return 0;
  for (i = ((H*)a)->i; i != -1; ) {
    E *e = &s->e[i >> 1];
    int k = i & 1;
    i = e->r[k].next;
    if (e->r[(k - 1) & 1].key == b->k && !e->f) return 0;
  }
  return 1;
}
