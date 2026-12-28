typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#pragma pack(push,4)
typedef struct { u64 a; char t; u64 v; } Q;
#pragma pack(pop)
void sub_140c17a30(Q* s){ if(s->t=='c' && (((int*)s)[4]==2||((int*)s)[4]==5)){ s->t='C'; s->v=2; }
 else if(s->t=='C' && ((int*)s)[4]==1){ s->t='c'; s->v=1; }
 else if(s->t=='s' && (((int*)s)[4]==2||((int*)s)[4]==5)){ s->t='S'; s->v=12; }
 else if(s->t=='S' && ((int*)s)[4]==1){ s->t='s'; s->v=11; } }
