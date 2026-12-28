typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
void sub_140bb4800(char *p,void *a){typedef void (*Fn)(void*,void*,void*);Fn f=AT(Fn,p,0x18);if(f)f(AT(void*,p,0x28),AT(void*,p,8),a);}
