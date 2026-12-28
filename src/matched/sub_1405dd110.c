#include <emmintrin.h>
struct S2 { char d[0x20]; };
void sub_140a43090(struct S2*, void*, unsigned __int64);
void sub_1405dd110(void* a, void* b, unsigned int c, struct S2* out){ struct S2 t; sub_140a43090(&t,b,c); *out=t; }
