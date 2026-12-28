#include <xmmintrin.h>
#include <emmintrin.h>
void sub_140e42a20(void*,__m128);
void sub_14059c9b0(void**p,const float*v){
  sub_140e42a20(*p,_mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)v)),_mm_load_ss(v+2)));
}
