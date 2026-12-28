struct V{ virtual ~V(); };
extern void* g_1418080e0;
void sub_140930170(char* m){ if(m!=g_1418080e0){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
