struct V{ virtual ~V(); };
extern void* g_1418091b8;
void sub_14099b400(char* m){ if(m!=g_1418091b8){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
