__declspec(dllimport) int F(void*); void e(int); char f(void**p){if(*p==(void*)-1){e(8); return 0;} return F(*p)!=0;}
