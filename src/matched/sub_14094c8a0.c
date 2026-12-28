struct V{ virtual ~V(); };
extern void* g_1418082a0;
void sub_14094c8a0(char* m){ if(m!=g_1418082a0){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
