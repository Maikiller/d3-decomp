struct V{ virtual ~V(); };
extern void* g_141871cc0;
void sub_140ee1780(char* m){ if(m!=g_141871cc0){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
