struct V{ virtual ~V(); };
extern void* g_14178f5f8;
void sub_1407c36a0(char* m){ if(m!=g_14178f5f8){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
