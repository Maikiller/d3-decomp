typedef struct{char p[0x20];unsigned __int64 x;char q[8];unsigned __int64 y;}S;
void sub_1407f05d0(S*);
void sub_1407f0ac0(S*a,unsigned __int64 b){ a->y=b; while(a->x>a->y) sub_1407f05d0(a); }
