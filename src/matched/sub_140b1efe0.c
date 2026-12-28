typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { void *a; char *p; u64 len; } V;
unsigned char sub_140b1efe0(void *self, V *v)
{
    int i = 0; char *p;
    V *w = (V*)((char*)v - 0);
    if (*(u64*)((char*)v+8)) {
        p = *(char**)v;
        do {
            char c = *p;
            if (!(c=='.' || (c>='0'&&c<='9') || (c>='A'&&c<='Z') || c=='_' || (c>='a'&&c<='z'))) return 0;
            i++; p++;
        } while ((u64)i < *(u64*)((char*)v+8));
    }
    return 1;
}
