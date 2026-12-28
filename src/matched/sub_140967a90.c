struct V{ virtual ~V(); };
extern void* g_141808910;
void sub_140967a90(char* m){ if(m!=g_141808910){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
