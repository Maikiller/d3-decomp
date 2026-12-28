typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
typedef struct { u32 id; char p[12]; } E;
u8 sub_140d9d9a0(E *t, u32 n, u32 id) {
    u32 i;
    for (i = 0; i < n; i++)
        if (t[i].id == id) return 1;
    return 0;
}
