typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
int sub_140188df0(void*); char *sub_14017dce0(void*); int sub_140782500(char*);
int sub_140733940(void *a, int *out, char *p){
 switch(*(int*)(p+0x20)){ case 0: *out=sub_140188df0(p); return 1; case 6: *out=sub_140782500(sub_14017dce0(p+8)); return 1;
 default: *out=sub_140188df0(p); return 1; } }
