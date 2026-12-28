// flags: /O2 /GS- /TP
extern "C" {
int c1(); int sub_140737820(int a,int b){ if(a!=-1 && b!=-1) return c1()==0; return 0; }
}
