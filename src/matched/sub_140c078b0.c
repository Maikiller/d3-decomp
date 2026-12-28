// flags: /O2 /GS- /TP
extern "C" {
int* c1(char*,int); bool sub_140c078b0(char* p){ int* r=c1(p+8,*(int*)(p+0x4c)); ++*(int*)(p+0x54); return *(int*)(p+0x54)!=r[1]; }
}
