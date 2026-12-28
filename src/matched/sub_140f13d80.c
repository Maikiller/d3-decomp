struct V{ virtual ~V(); };
extern void* g_141872510;
void sub_140f13d80(char* m){ if(m!=g_141872510){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
