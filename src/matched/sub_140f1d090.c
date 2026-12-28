struct V{ virtual ~V(); };
extern void* g_1418726d8;
void sub_140f1d090(char* m){ if(m!=g_1418726d8){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
