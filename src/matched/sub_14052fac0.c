// flags: /O2 /TP /GS-
extern "C" char gd; extern "C" int g(); extern "C" void h(int,void*);
extern "C" void sub_14052fac0(){ int r=g(); if(r!=-1) h(r,&gd); }
