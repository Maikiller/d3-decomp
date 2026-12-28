struct V{ virtual ~V(); };
extern void* g_14175fc30;
void sub_140751e80(char* m){ if(m!=g_14175fc30){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
