typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct{u64 a,b;} P; typedef void (*F)(void*,P,void*,void*);
void sub_1406da050(F f, void** a, P* b, void* c, void* d){ f(*a,*b,c,d); }
