struct V{ virtual ~V(); };
extern void* g_141808800;
void sub_1409619b0(char* m){ if(m!=g_141808800){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
