struct V{ virtual ~V(); };
extern void* g_14178f738;
void sub_1407c2e00(char* m){ if(m!=g_14178f738){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
