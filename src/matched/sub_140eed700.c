struct V{ virtual ~V(); };
extern void* g_141871dd0;
void sub_140eed700(char* m){ if(m!=g_141871dd0){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
