struct V{ virtual ~V(); };
extern void* g_1418081c8;
void sub_14094cc20(char* m){ if(m!=g_1418081c8){ delete *(V**)(m+0x20); delete *(V**)(m+0x28); delete *(V**)(m+0x30); delete *(V**)(m+0x38); delete *(V**)(m+0x40); } }
