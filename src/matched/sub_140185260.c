typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
struct O{ virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14(); virtual void go(void*); }; void sub_140189640(void*,void*,int);
extern "C" void sub_140185260(void *a, char *b){ char buf[0xc0]; sub_140189640(buf,*(O**)(b+0x38),0); (*(O**)(b+0x38))->go(buf); }
