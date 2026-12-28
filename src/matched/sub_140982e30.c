struct V{ virtual ~V(); };
extern void* g_141808e10;
void sub_140982e30(char* m){ if(m!=g_141808e10){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
