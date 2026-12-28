typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
typedef struct { int id; char p[0x14]; const char *name; char q[0x20]; } E;
extern E g_tbl[]; extern E g_end[];
__declspec(dllimport) int _stricmp(const char*, const char*);
int sub_140889210(const char *s)
{
    E *e;
    e = g_tbl;
    do {
        if (!_stricmp(e->name, s)) return e->id;
        e++;
    } while ((i64)e < (i64)g_end);
    return -1;
}
