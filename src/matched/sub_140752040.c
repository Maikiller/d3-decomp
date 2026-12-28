struct V{ virtual ~V(); };
extern void* g_14175fc48;
void sub_140752040(char* m){ if(m!=g_14175fc48){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); delete *(V**)(m+0x28); delete *(V**)(m+0x40); delete *(V**)(m+0x48); } }
