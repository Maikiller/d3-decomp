struct V{ virtual ~V(); };
extern void* g_141871e10;
void sub_140eed680(char* m){ if(m!=g_141871e10){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); delete *(V**)(m+0x28); delete *(V**)(m+0x30); delete *(V**)(m+0x38); } }
