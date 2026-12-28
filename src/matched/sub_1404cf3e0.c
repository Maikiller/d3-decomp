typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned __int64 u64;
typedef __int64 s64;
typedef struct { int id; u16 next; u8 pad[0x5c70-6]; } E;
typedef struct { u8 p0[0x100]; u32 cap; u8 p1[4]; u16 last; u8 p2[2]; u32 count; u8 p3[2]; u16 head; u32 nfree; u8 p4[8]; E *data; } A;
E *sub_1404cf3e0(A *a, u16 *it, E **p)
{
    if (*it == 0xffff) {
        *it = 0;
        *p = a->data;
    } else {
        (*p)++;
        (*it)++;
    }
    if (a->last != 0xffff) {
        while (*it <= a->last) {
            if ((*p)->id != -1)
                return *p;
            (*p)++;
            (*it)++;
        }
    }
    return 0;
}
