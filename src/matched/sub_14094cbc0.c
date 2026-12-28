struct V{ virtual ~V(); };
extern void* g_1418082c8;
void sub_14094cbc0(char* m){ if(m!=g_1418082c8){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
