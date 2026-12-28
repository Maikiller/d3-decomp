typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
int sub_140188d80(void*); void sub_140171830(int,const char*,int,int); __declspec(noreturn) void sub_140176250(int); extern const char g_140fc6ead[];
int sub_140187a90(void *a, int *out, char *p){
 switch(*(int*)(p+0x20)){ case 0: break; case 6: sub_140171830(0,g_140fc6ead,0x92,1); sub_140176250(1); default: *out=sub_140188d80(p); break; }
 return 1; }
