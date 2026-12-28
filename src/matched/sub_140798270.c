struct M{ virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual bool IsInit() const; };
extern char* g_14178f830;
inline bool hb(char* m,int i){ return (*(unsigned*)(m+0x10)&(1u<<(i%32)))!=0; }
bool sub_140798270(char* m){
 if((*(unsigned*)(m+0x10)&0xf)!=0xf) return false;
 if(hb(m,0)){ M* s=*(M**)(m+0x18); if(!(s?s:*(M**)(g_14178f830+0x18))->IsInit()) return false; }
 if(hb(m,1)){ M* s=*(M**)(m+0x20); if(!(s?s:*(M**)(g_14178f830+0x20))->IsInit()) return false; }
 return true; }
