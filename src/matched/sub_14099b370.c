struct V{ virtual ~V(); };
extern void* g_1418091a8;
void sub_14099b370(char* m){ if(m!=g_1418091a8){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
