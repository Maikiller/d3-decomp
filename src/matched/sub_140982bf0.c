struct V{ virtual ~V(); };
extern void* g_141808dd8;
void sub_140982bf0(char* m){ if(m!=g_141808dd8){ delete *(V**)(m+0x18); delete *(V**)(m+0x38); } }
