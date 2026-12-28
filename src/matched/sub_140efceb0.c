struct V{ virtual ~V(); };
extern void* g_141872150;
void sub_140efceb0(char* m){ if(m!=g_141872150){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
