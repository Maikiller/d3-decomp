struct V{ virtual ~V(); };
extern void* g_141808258;
void sub_14094ca40(char* m){ if(m!=g_141808258){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
