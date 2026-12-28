typedef struct O O; typedef void(*FN)(O*,int,int); struct O{FN*vt;}; typedef struct{char p[0x4c8];O*o;}S; void f(S*s,int x){O*o=s->o; o->vt[0x1c8/8](o,0x34,x);} /* sub_140388ab0 */
