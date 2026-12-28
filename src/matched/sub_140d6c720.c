typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef struct { char p[0x80]; void *cur; char q[8]; void *fn; } T;
typedef struct { T *t; } S;
int sub_140d6c720(S *s) {
    T *t;
    if (s && (t = s->t) != 0 && t->fn) { t->cur = s; return 0; }
    return 6;
}
