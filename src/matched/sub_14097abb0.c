struct V{ virtual ~V(); };
extern void* g_141808c30;
void sub_14097abb0(char* m){ if(m!=g_141808c30){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
