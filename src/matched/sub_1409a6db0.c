#include <string.h>
void sub_140af70a0(void*);
struct U{ void* p; void Clear(){ if(p) sub_140af70a0(this); } };
void sub_1409a6d40(void*);
inline bool hb(char* m,int i){ return (*(unsigned*)(m+0x10)&(1u<<(i%32)))!=0; }
void sub_1409a6db0(char* m){ unsigned& h=*(unsigned*)(m+0x10); if(h&0x3){ *(int*)(m+0x20)=0; if(hb(m,1)){ if(*(void**)(m+0x18)) sub_1409a6d40(*(void**)(m+0x18)); } } memset(&h,0,4); ((U*)(m+0x8))->Clear(); }
