struct V{ virtual ~V(); };
extern void* g_141808e00;
void sub_140982d20(char* m){ if(m!=g_141808e00){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
