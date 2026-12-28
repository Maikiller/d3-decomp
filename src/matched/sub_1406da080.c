typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{u64 a,b;} P; typedef void (*F)(void*,P,int,int,void*);
void sub_1406da080(F f, void** a, P* b, int* c, int* d, void* e){ f(*a,*b,*c,*d,e); }
