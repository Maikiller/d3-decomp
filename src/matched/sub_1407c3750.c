struct V{ virtual ~V(); };
extern void* g_14178f5d8;
void sub_1407c3750(char* m){ if(m!=g_14178f5d8){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
