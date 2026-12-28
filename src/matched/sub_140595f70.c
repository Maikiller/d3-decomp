// flags: /O2 /GS- /TP
extern "C" {
int* c1(); void sub_140595f70(void* a,void* b,int* s){ int* r=c1(); r[0]|=2; r[4]=s[0]; r[5]=s[1]; r[6]=s[2]; }
}
