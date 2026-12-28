struct V{ virtual ~V(); };
extern void* g_141809d88;
void sub_1409df7b0(char* m){ if(m!=g_141809d88){ delete *(V**)(m+0x18); delete *(V**)(m+0x30); } }
