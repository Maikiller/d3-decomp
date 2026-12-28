struct V{ virtual ~V(); };
extern void* g_141872268;
void sub_140f0b3c0(char* m){ if(m!=g_141872268){ delete *(V**)(m+0x18); delete *(V**)(m+0x28); } }
