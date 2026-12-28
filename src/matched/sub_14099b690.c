struct V{ virtual ~V(); };
extern void* g_141809178;
void sub_14099b690(char* m){ if(m!=g_141809178){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
