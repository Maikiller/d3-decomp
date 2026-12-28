struct V{ virtual ~V(); };
extern void* g_141872688;
void sub_140f1d120(char* m){ if(m!=g_141872688){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
