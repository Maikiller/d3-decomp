// flags: /O2 /GS- /TP
extern "C" {
void c1(void*,int); extern void* g; void sub_14059ba70(){ if(g){ c1(g,0); g=0; } }
}
