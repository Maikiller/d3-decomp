struct R { char p[0x150]; void* q; };
struct R* sub_1405db520(void);
void sub_140534630(void*, int);
void sub_1406ce4e0(void*, void*);
void sub_1406d2780(void* a, void* b){ struct R* r = sub_1405db520(); if(r->q) sub_140534630(r->q, 8); sub_1406ce4e0(a,b); }
