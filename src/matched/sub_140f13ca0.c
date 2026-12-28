struct V{ virtual ~V(); };
extern void* g_141872520;
void sub_140f13ca0(char* m){ if(m!=g_141872520){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
