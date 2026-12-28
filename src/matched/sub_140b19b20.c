typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { char *p; u64 len; } V;
unsigned char sub_140b19b20(V *v)
{
    int i = 0; char *p;
    if (v->len) {
        p = v->p;
        do {
            char c = *p;
            if (!((c>='a'&&c<='z') || (c>='A'&&c<='Z') || (c>='0'&&c<='9') || c=='_')) return 0;
            i++; p++;
        } while ((u64)i < v->len);
    }
    return 1;
}
