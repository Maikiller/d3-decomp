// flags: /O2 /GS- /TP
extern "C" {
int c1(); int sub_1406ed0e0(){ int r=c1(); if(r!=5) return r==6; return 1; }
}
