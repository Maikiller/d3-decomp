__declspec(dllimport) int D(int);
void f(char* s){ if(s){ for(;*s;++s) *s=(char)D(*s); } }
