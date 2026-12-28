struct V{ virtual ~V(); };
extern void* g_141808250;
void sub_14094c9c0(char* m){ if(m!=g_141808250){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); delete *(V**)(m+0x28); delete *(V**)(m+0x78); delete *(V**)(m+0x80); } }
