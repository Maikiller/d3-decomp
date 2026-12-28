typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
typedef struct { int id; u16 next; u8 pad[0x5c70-6]; } E;
typedef struct { u8 p0[0x100]; u32 cap; u8 p1[4]; u16 last; u8 p2[2]; u32 count; u8 p3[2]; u16 head; u32 nfree; u8 p4[8]; E *data; } A;
void sub_1404cf220(A *a, E *e)
{
    u16 idx = (u16)e->id;
    if (e->id != -1) {
        e->id = -1;
        e->next = a->head;
        a->nfree++;
        a->head = idx;
        if (idx == a->last) {
            do {
                e--;
                a->last--;
            } while (a->last != 0xffff && e->id == -1);
        }
        a->count--;
    }
}
