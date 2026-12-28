typedef struct O O; typedef int(*FN)(O*); struct O{FN*vt;}; typedef struct{char p[0x4c8];O*o;}S; int f(S*s){O*o=s->o; return o->vt[0x148/8](o)==0;} /* sub_1401aac00 */
