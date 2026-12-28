typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define U(p,o) (*(u32*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define F(p,o) (*(float*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
int sub_1401ebdf0(void *p)
{
 if(Q(p,0x960)||Q(p,0x968)||Q(p,0x970)||Q(p,0x978)||Q(p,0x980)||Q(p,0x988)||Q(p,0x990)) return 1; return Q(p,0x998)!=0;
}
