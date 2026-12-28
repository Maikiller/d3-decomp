struct V{ virtual ~V(); };
extern void* g_14178f850;
void sub_1407c2e90(char* m){ if(m!=g_14178f850){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
