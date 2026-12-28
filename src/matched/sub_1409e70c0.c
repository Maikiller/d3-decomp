struct V{ virtual ~V(); };
extern void* g_141809fb8;
void sub_1409e70c0(char* m){ if(m!=g_141809fb8){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
