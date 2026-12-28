typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
typedef struct { int id; u16 next; u8 pad[0x5c70-6]; } E;
typedef struct { u8 p0[0x100]; u32 cap; u8 p1[4]; u16 last; u8 p2[2]; u32 count; u8 p3[2]; u16 head; u32 nfree; u8 p4[8]; E *data; } A;
void sub_1404cf190(A *a)
{
    if (a) {
        u16 i;
        a->last = 0xffff;
        a->count = 0;
        a->head = 0;
        a->nfree = a->cap;
        for (i = 0; (u32)i < a->cap; ) {
            E *e = &a->data[i];
            i++;
            e->id = -1;
            e->next = i;
        }
        a->data[a->cap - 1].next = 0xffff;
    }
}
