struct V{ virtual ~V(); };
extern void* g_141871e00;
void sub_140eed4b0(char* m){ if(m!=g_141871e00){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); delete *(V**)(m+0x28); delete *(V**)(m+0x30); delete *(V**)(m+0x38); } }
