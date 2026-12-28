struct V{ virtual ~V(); };
extern void* g_1418726d0;
void sub_140f1d040(char* m){ if(m!=g_1418726d0){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
