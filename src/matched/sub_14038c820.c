__declspec(dllimport) void F(int);
void f(char*p){F(*(int*)(p+0x2d0));}
