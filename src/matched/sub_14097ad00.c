struct V{ virtual ~V(); };
extern void* g_141808c60;
void sub_14097ad00(char* m){ if(m!=g_141808c60){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
