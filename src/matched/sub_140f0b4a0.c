struct V{ virtual ~V(); };
extern void* g_141872270;
void sub_140f0b4a0(char* m){ if(m!=g_141872270){ delete *(V**)(m+0x18); delete *(V**)(m+0x28); } }
