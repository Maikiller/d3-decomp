struct V{ virtual ~V(); };
extern void* g_141808e08;
void sub_140982d70(char* m){ if(m!=g_141808e08){ delete *(V**)(m+0x18); delete *(V**)(m+0x38); } }
