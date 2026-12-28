typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
struct Str { u64 d[3]; Str(); Str(const char*); ~Str(); const char *c_str(); const char *format(const char*, ...); };
char *sub_140ebdd30(const char*); void sub_14017dbf0(void*, const char*);
struct C { virtual void v0(); virtual void v1(); virtual void v2(); virtual Str get(); };
void sub_140733670(C *c, void *b, int *p, void *o)
{
    if (*p != -1 && *p != 0)
        sub_14017dbf0(o, sub_140ebdd30(c->get().c_str()));
    else
        sub_14017dbf0(o, "");
}
