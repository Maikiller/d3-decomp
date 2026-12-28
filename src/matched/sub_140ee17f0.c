struct V{ virtual ~V(); };
extern void* g_141871cc8;
void sub_140ee17f0(char* m){ if(m!=g_141871cc8){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
