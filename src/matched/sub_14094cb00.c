struct V{ virtual ~V(); };
extern void* g_141808268;
void sub_14094cb00(char* m){ if(m!=g_141808268){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
