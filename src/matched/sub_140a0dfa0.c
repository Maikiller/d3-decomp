typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define D(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
int sub_140a0dfa0(u8 *s)
{
 if((u8)(*s-'0')>9) return 0;
 s++;
 while(*s>='0' && *s<='9') s++;
 if(*s=='}') return 1;
 if(*s!=',') return 0;
 s++;
 if(*s=='}') return 1;
 if((u8)(*s-'0')>9) return 0;
 s++;
 while(*s>='0' && *s<='9') s++;
 return *s=='}';
}
