typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
typedef struct { int a,b,c,k; } E;
E* sub_140389770(char* p, int i) { E* b=*(E**)(p+1528); if(b){ E* e=&b[i]; return e->k==-1 ? 0 : e; } return 0; }
