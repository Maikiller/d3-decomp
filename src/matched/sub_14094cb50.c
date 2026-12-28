struct V{ virtual ~V(); };
extern void* g_141808220;
void sub_14094cb50(char* m){ if(m!=g_141808220){ delete *(V**)(m+0x18); delete *(V**)(m+0x30); } }
