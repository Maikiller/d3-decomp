typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
struct Str { u64 d[3]; Str(); Str(const char*); ~Str(); const char *c_str(); const char *format(const char*, ...); };
char *sub_140ebdd30(const char*); void sub_14017dbf0(void*, const char*); Str sub_1406e0c90(int,int);
void sub_140730ec0(void *a, void *b, int *p, void *o)
{
    int v = *p;
    if (v != -1)
        sub_14017dbf0(o, sub_140ebdd30(sub_1406e0c90(v, 1).c_str()));
    else
        sub_14017dbf0(o, "");
}
