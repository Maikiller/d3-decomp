struct V{ virtual ~V(); };
extern void* g_141801170;
void sub_1408e1220(char* m){ if(m!=g_141801170){ delete *(V**)(m+0x18); delete *(V**)(m+0x38); } }
