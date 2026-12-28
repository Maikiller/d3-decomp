typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{int k; int a,b,c,d,e;} E0;
typedef struct{ int k; int x[3]; double y; } E;
void sub_140343d80(E *first, E *last){ E *i; for(i=first+1;i!=last;++i){ E v=*i; E *h=i; while(h!=first && v.k<(h-1)->k){ *h=*(h-1); --h; } *h=v; } }
