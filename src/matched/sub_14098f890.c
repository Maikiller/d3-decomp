struct V{ virtual ~V(); };
extern void* g_141808f00;
void sub_14098f890(char* m){ if(m!=g_141808f00){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
