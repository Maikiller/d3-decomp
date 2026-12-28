struct V{ virtual ~V(); };
extern void* g_141872530;
void sub_140f13d10(char* m){ if(m!=g_141872530){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
