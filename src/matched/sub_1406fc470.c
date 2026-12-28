typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
char sub_140120220(int,u32,void*); void sub_1401204a0(void*); u64 sub_140112340(void);
void sub_1406fc470(char *a){
 while(!sub_140120220(0,0x80000000,P(a,0x98)+0x78));
 sub_1401204a0(P(a,0x98)); { u64 v=sub_140112340(); Q(P(a,0x98),0x80)=v; } }
