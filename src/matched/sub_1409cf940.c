struct M{ virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual bool IsInit() const; };
extern char* g_141809bb0;
bool sub_1409cf940(char* m){ if(*(unsigned*)(m+0x10)&1){ M* s=*(M**)(m+0x18); if(!(s?s:*(M**)(g_141809bb0+0x18))->IsInit()) return false; } return true; }
