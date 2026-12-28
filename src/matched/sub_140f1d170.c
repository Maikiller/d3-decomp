struct V{ virtual ~V(); };
extern void* g_1418726a8;
void sub_140f1d170(char* m){ if(m!=g_1418726a8){ delete *(V**)(m+0x18); delete *(V**)(m+0x28); } }
