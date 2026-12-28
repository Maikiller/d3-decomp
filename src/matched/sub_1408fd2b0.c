// sub_1408fd2b0 (30 bytes) flags: /O2 /GS- /TP
struct S { char p[0x18]; int x; };
void sub_1408fd280(int,int,int,void*);
bool f(S* s,void* b){ sub_1408fd280(1,0,s->x,b); return true; }
