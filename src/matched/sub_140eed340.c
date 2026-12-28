struct V{ virtual ~V(); };
extern void* g_141871de8;
void sub_140eed340(char* m){ if(m!=g_141871de8){ delete *(V**)(m+0x18); delete *(V**)(m+0x38); delete *(V**)(m+0x40); delete *(V**)(m+0x48); delete *(V**)(m+0x50); } }
