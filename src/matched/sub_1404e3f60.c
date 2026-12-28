#define T 6.2831854820251465f
#define P 3.1415927410125732f
float f(float a, float b){
  float x=b-a;
  if(x<-50.26548385620117f) x=-50.26548385620117f;
  else x = x<50.26548385620117f?x:50.26548385620117f;
  while(x<0.0f) x+=T;
  while(x>T) x-=T;
  if(x>P) return x-T;
  return x;
}
