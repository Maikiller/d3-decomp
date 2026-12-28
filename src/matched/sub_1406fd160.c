typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
char sub_140120220(u32,int,void*); void sub_1401204b0(void*);
void sub_1406fd160(char *a){
 while(!sub_140120220(0x80000000,0,P(a,0x98)+0x78));
 Q(P(a,0x98),0x80)=0; sub_1401204b0(P(a,0x98)); }
