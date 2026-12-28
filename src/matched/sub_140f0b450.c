struct V{ virtual ~V(); };
extern void* g_141872280;
void sub_140f0b450(char* m){ if(m!=g_141872280){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
