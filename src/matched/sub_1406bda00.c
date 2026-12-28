struct S { char d[0x28]; ~S(); };
struct X { S get(); };
bool sub_1405dc2b0(S*);
int sub_1406bda00(void* a, X* b){ return sub_1405dc2b0(&b->get()); }
