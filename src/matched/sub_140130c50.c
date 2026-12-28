typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned char u8;
typedef struct{ union{char buf[16]; char*ptr;}u; u64 size; u64 res;}Str;
void* sub_1401322b0(const char*);
u8 f(void**p){ Str*s; if(*p) return 1; s=(Str*)(p+1); return (*p=sub_1401322b0(s->res>0xf?s->u.ptr:s->u.buf))!=0; }
