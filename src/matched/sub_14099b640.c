struct V{ virtual ~V(); };
extern void* g_141809188;
void sub_14099b640(char* m){ if(m!=g_141809188){ delete *(V**)(m+0x18); delete *(V**)(m+0x20); } }
