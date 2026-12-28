typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
u8 sub_140178f60(void*,u8*,int); void sub_14017a620(void*,int);
char sub_14017b060(char *a, u8 b, int c){
 u8 v=b; if(sub_140178f60(a+0xa8,&v,5)!=b && c) sub_14017a620(a,c); return 1; }
