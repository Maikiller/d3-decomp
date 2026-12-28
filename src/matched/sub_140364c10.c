/* 0x140364c10 */
typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct U { char p0[0x30]; int v; char p1[0x688-0x34]; struct U *next; } U;
typedef struct R { char p0[0x160]; U **head; char p1[0x178-0x168]; struct R *next; } R;
typedef struct C { char p0[0x10]; R *first; char p1[0x48-0x18]; struct C *next; } C;
int sub_140364c10(C *m) { C *c = (C*)m->first; while (c) { R *r = c->first; c = c->next; while (r) { U *u = *r->head; r = r->next; while (u) { U *t = u; u = u->next; if (t->v != -1) return 1; } } } return 0; }
