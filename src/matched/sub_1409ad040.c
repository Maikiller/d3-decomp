struct V{ virtual ~V(); };
extern void* g_141809558;
void sub_1409ad040(char* m){ if(m!=g_141809558){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
