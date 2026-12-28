struct O { char p[0x428]; int f; };
void* sub_1405db4e0(void);
void sub_1405fe960(void*, void*);
void* sub_14017dce0(void*);
void sub_1406411a0(void*);
void sub_1404a0130(void*, int);
void sub_1404a1260(void*, void*);
void sub_14056d2b0(struct O* o, void* b){ void* r=sub_1405db4e0(); if(r){ sub_1405fe960(r,b); sub_1406411a0(sub_14017dce0(o)); sub_1404a0130(o,o->f); o->f=0; sub_1404a1260(o,b);} }
