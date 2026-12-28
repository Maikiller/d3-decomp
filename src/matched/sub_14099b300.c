struct V{ virtual ~V(); };
extern void* g_1418091a0;
void sub_14099b300(char* m){ if(m!=g_1418091a0){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
