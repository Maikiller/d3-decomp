struct V{ virtual ~V(); };
extern void* g_141808dc8;
void sub_140982dc0(char* m){ if(m!=g_141808dc8){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
