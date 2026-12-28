struct V{ virtual ~V(); };
extern void* g_1417c40d0;
void sub_14089a2f0(char* m){ if(m!=g_1417c40d0){ delete *(V**)(m+0x18); delete *(V**)(m+0x28); } }
