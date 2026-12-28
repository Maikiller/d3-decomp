struct V{ virtual ~V(); };
extern void* g_14178f5c0;
void sub_1407c3610(char* m){ if(m!=g_14178f5c0){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
