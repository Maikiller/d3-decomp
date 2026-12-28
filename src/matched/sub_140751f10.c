struct V{ virtual ~V(); };
extern void* g_14175fc20;
void sub_140751f10(char* m){ if(m!=g_14175fc20){ delete *(V**)(m+0x18); delete *(V**)(m+0x38); } }
