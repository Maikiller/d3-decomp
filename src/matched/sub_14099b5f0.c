struct V{ virtual ~V(); };
extern void* g_1418091b0;
void sub_14099b5f0(char* m){ if(m!=g_1418091b0){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
