/* 0x1404c8350 */
typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { char p[0x108]; u16 last; u16 p1; int live; u16 p2; u16 freeh; int nfree; } P;
void sub_1404c8350(P *p, int *e) { u16 idx = *(u16*)e; if (*e != -1) { *e = -1; ((u16*)e)[2] = p->freeh; p->nfree++; p->freeh = idx; if (idx == p->last) { do { --p->last; e = (int*)((char*)e - 128); } while (p->last != 0xffff && *e == -1); } p->live--; } }
