extern float powf(float, float);
float sub_14059b870(int x){
  if(x <= -10000) return 0.0f;
  if(x >= 0) return 1.0f;
  return powf(10.0f, x * 0.0005f);
}
