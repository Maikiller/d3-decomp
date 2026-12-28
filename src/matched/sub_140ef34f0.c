struct V{ virtual ~V(); };
extern void* g_141871f30;
void sub_140ef34f0(char* m){ if(m!=g_141871f30){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
