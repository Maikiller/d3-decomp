typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
void sub_140189640(void*, void*, int);
struct O { virtual void v0(); virtual void v1(); virtual int v2(); };
struct S { char p[0x38]; O *o; };
void sub_140185830(void *a, S *s, char *out)
{
    char buf[0xc0];
    sub_140189640(buf, s->o, 0);
    *(int*)(out + s->o->v2()) = 0;
}
