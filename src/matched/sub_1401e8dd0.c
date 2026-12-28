typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
typedef void (*Fn)(void*);
int sub_1401e8dd0(char *p)
{
 if(!I(p,0x480)) return 0;
 if(*(Fn*)(p+0x4e0)) (*(Fn*)(p+0x4e0))(p+0x30);
 I(p,0x480)=0; return 1;
}
