#include <xmmintrin.h>
#include <emmintrin.h>
typedef struct { __m128 a,b; } B2;
void sub_140e42e50(void*,B2);
void sub_14059ca70(void**p,const float*v){
  B2 t;
  t.a=_mm_loadu_ps(v);
  t.b=_mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)(v+4))),_mm_load_ss(v+6));
  sub_140e42e50(*p,t);
}
