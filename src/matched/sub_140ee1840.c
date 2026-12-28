struct V{ virtual ~V(); };
extern void* g_141871cd0;
void sub_140ee1840(char* m){ if(m!=g_141871cd0){ delete *(V**)(m+0x18); delete *(V**)(m+0x38); } }
