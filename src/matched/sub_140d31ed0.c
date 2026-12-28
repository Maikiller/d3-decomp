typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
typedef struct{void*next,*prev;}L;
int sub_140d31ed0(u8*c,L*h,void*unused,u8**out){int n=F(int,c,0x5f0);int i;u8*a=0,*e;for(i=0;i<n;i++){a=F(u8*,c,0x5f8);if(!a[i*0xc8+0x1c])goto found;}return 0x1c;found:e=a+(s64)i*0xc8;e[0x1c]=1;{L*hd=(L*)((u8*)h+8),*x=(L*)e;x->next=hd->next;x->prev=hd;((L*)x->next)->prev=x;((L*)x->prev)->next=x;}e[0x3b]=0;F(u64,e,0x64)=0;F(u32,e,0x70)=0x40;F(u32,e,0x6c)=0x400000;F(u32,e,0x74)=0;e[0x78]=0;F(u64,e,0x7c)=0;F(u32,e,0x88)=0x80;F(u32,e,0x84)=0x800000;F(u32,e,0x8c)=0;e[0x90]=0;F(u64,e,0x94)=0;F(u64,e,0x9c)=0;F(u32,e,0xa4)=0;e[0xa8]=0;F(u32,e,0xb0)=0x400;if(out)*out=e;return 0;}
