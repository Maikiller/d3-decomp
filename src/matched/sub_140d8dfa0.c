typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef struct { void *a, *b, *c, *d; } R;
typedef struct { char p[0x53c]; u32 limit; char q[4]; u32 base; char r[8]; void **v; } S;
int sub_140d8dfa0(S *s, u32 idx, R *r) {
    r->a = 0; r->b = 0; r->c = 0; r->d = 0;
    idx += s->base;
    if (idx >= s->limit) return 1;
    r->b = r->d = s->v[idx];
    r->c = s->v[idx + 1];
    return 0;
}
