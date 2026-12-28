// flags: /O2 /TP /GS-
extern "C" int g(int); extern "C" void h(int,int);
extern "C" void sub_1404ce4a0(int a){ int r=g(a); if(r!=-1) h(a,r); }
