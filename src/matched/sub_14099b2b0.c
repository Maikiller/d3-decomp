struct V{ virtual ~V(); };
extern void* g_141809150;
void sub_14099b2b0(char* m){ if(m!=g_141809150){ delete *(V**)(m+0x18); delete *(V**)(m+0x28); } }
