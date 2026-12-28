typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
void sub_140bb47e0(char *p){typedef void (*Fn)(void*,void*);Fn f=AT(Fn,p,0x20);if(f)f(AT(void*,p,0x28),AT(void*,p,8));}
