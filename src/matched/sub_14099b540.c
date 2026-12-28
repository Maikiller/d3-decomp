struct V{ virtual ~V(); };
extern void* g_1418091c0;
void sub_14099b540(char* m){ if(m!=g_1418091c0){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
