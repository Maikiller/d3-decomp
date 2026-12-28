// flags: /O2 /GS- /TP
extern "C" {
int* c1(); void sub_140595c70(void* a,void* b,int* s){ int* r=c1(); r[0]|=1; r[1]=s[0]; r[2]=s[1]; r[3]=s[2]; }
}
