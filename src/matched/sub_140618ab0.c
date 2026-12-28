typedef char*(*F)(void*);
int sub_140618ab0(void*o,void*b,void**c){ char*r=(*(F**)o)[106](o); if(r){ *c=*(void**)(r+0x38); return 1; } return 0; }
