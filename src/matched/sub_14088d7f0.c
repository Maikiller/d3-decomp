#include <string.h>
void sub_140af70a0(void*);
struct U{ void* p; void Clear(){ if(p) sub_140af70a0(this); } };
void sub_140749f50(void*);
void sub_14088d7f0(char* m){ unsigned& h=*(unsigned*)(m+0x10); if(h&0x3){ if(h&1){ if(*(void**)(m+0x18)) sub_140749f50(*(void**)(m+0x18)); } *(int*)(m+0x20)=0; } memset(&h,0,4); ((U*)(m+0x8))->Clear(); }
