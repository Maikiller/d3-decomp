void sub_140a60220(void*, void*);
char* sub_140a60260(char* f, char* l, char* d){ for(; f!=l; f+=0x20, d+=0x20) sub_140a60220(f,d); return d; }
