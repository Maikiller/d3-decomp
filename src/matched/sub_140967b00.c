struct V{ virtual ~V(); };
extern void* g_1418088e0;
void sub_140967b00(char* m){ if(m!=g_1418088e0){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
