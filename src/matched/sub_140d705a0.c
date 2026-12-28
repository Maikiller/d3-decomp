typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef struct { void *base; int len; int pos; char p[0x10]; void *a; void *b; char q[8]; void *c; } S;
void sub_140d705a0(S *s, void *base, int len) {
    s->base = base;
    s->pos = 0;
    s->c = 0;
    s->a = 0;
    s->b = 0;
    s->len = len;
}
