// flags: /O2 /GS- /TP
extern "C" {
void* c1(int,int,int,int); extern void* g; void sub_14030f640(){ g=c1(0xd0,4,0,1); }
}
