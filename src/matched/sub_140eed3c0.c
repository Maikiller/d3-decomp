struct V{ virtual ~V(); };
extern void* g_141871df8;
void sub_140eed3c0(char* m){ if(m!=g_141871df8){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); delete *(V**)(m+0x28); delete *(V**)(m+0x30); delete *(V**)(m+0x38); } }
