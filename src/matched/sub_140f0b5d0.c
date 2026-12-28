struct V{ virtual ~V(); };
extern void* g_1418721d0;
void sub_140f0b5d0(char* m){ if(m!=g_1418721d0){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
