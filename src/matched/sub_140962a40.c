typedef unsigned char u8; typedef unsigned int u32; typedef unsigned __int64 u64;
#define P(b,o) (*(char**)((char*)(b)+(o)))
bool sub_140af7d80(void* in, u32* v);
int sub_140af7790(void* in, int len);
bool sub_14092fd20(void* m, void* in);
void sub_140af76c0(void* in, int lim);
inline bool rv(char* in, u32* v){ u8* p=*(u8**)(in+0x8); if(p<*(u8**)(in+0x10) && *p<0x80){ *v=*p; *(u8**)(in+0x8)=p+1; return true; } return sub_140af7d80(in,v); }
inline bool inc(char* in){ return ++*(int*)(in+0x38) <= *(int*)(in+0x3c); }
inline void dec(char* in){ if(*(int*)(in+0x38)>0) --*(int*)(in+0x38); }
bool sub_140962a40(char* in, void* m){ u32 len; if(!rv(in,&len)) return false; if(!inc(in)) return false; int lim=sub_140af7790(in,len); if(!sub_14092fd20(m,in)) return false; if(!*(bool*)(in+0x24)) return false; sub_140af76c0(in,lim); dec(in); return true; }
