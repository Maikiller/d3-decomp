struct V{ virtual ~V(); };
extern void* g_141871f38;
void sub_140ef3640(char* m){ if(m!=g_141871f38){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
