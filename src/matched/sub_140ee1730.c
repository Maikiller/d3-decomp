struct V{ virtual ~V(); };
extern void* g_141871cd8;
void sub_140ee1730(char* m){ if(m!=g_141871cd8){ delete *(V**)(m+0x18); delete *(V**)(m+0x38); } }
