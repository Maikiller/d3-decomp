int sub_1408f4d50(float *a, float *b, float *c, float *d, float *t){
 float a1 = (a[0]-d[0])*(b[1]-d[1]) - (b[0]-d[0])*(a[1]-d[1]);
 float a2 = (a[0]-c[0])*(b[1]-c[1]) - (b[0]-c[0])*(a[1]-c[1]);
 if (!(a2*a1 >= 0.0f)) {
  float a3 = (c[0]-a[0])*(d[1]-a[1]) - (c[1]-a[1])*(d[0]-a[0]);
  float a4 = a3 + a2 - a1;
  if (!(a4*a3 >= 0.0f)) { *t = a3 / (a3 - a4); return 1; } }
 return 0; }
