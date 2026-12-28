#include <math.h>
float f(float a, float b, float c){
  float d = b*b + (a+a)*c;
  d = d > 0.0f ? d : 0.0f;
  return (-b - sqrtf(d)) / a;
}
