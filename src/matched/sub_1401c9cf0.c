// flags: /O2 /GS- /TP
extern "C" {
int* c1(); int sub_1401c9cf0(){ int* p=c1(); if(p) return (*p&0x1004)==4; return 0; }
}
