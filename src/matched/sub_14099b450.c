struct V{ virtual ~V(); };
extern void* g_141809168;
void sub_14099b450(char* m){ if(m!=g_141809168){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
