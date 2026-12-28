struct V{ virtual ~V(); };
extern void* g_141808c28;
void sub_14097ac00(char* m){ if(m!=g_141808c28){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
