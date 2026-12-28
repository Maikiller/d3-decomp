typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { int id; u16 next; char pad[0x92]; } E;
typedef struct { char p0[0x108]; u16 last; char p2[2]; u32 count; char p3[2]; u16 freehead; u32 nfree; } P;
void sub_140261ee0(P *p, E *e)
{
    u16 i = *(u16*)e;
    if (e->id != -1) {
        e->id = -1;
        e->next = p->freehead;
        p->nfree++;
        p->freehead = i;
        if (i == p->last) {
            do { p->last--; e--; } while (p->last != 0xffff && e->id == -1);
        }
        p->count--;
    }
}
