struct V{ virtual ~V(); };
extern void* g_141872628;
void sub_140f168c0(char* m){ if(m!=g_141872628){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
