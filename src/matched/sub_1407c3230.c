struct V{ virtual ~V(); };
extern void* g_14178f4b8;
void sub_1407c3230(char* m){ if(m!=g_14178f4b8){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
