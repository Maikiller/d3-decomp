typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
int sub_1406ff960(void*,u32);
int sub_1406fc4c0(char *a, char *b, int c){
 volatile u32 *d=*(u32**)(b+0x10);
 if(d && !d[1]){ if(d[2]&1){ if(c && !sub_1406ff960(a,d[0])) return (D(a,0x28)>>15)&1; return 0; } return 1; }
 return 0; }
