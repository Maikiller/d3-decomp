struct V{ virtual ~V(); };
extern void* g_141808900;
void sub_140967b70(char* m){ if(m!=g_141808900){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
