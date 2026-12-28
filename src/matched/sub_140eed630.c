struct V{ virtual ~V(); };
extern void* g_141871dc8;
void sub_140eed630(char* m){ if(m!=g_141871dc8){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
