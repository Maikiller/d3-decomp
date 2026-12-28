void F(void*, int, void*, int, float, float);
extern const float c1, c2;
void f(char*a, int b){ F(a,b,a+8,9,100.0f,200.0f); }
