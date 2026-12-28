typedef unsigned __int64 u64;
char* sub_140c547d0(char* s, char c, u64 n){ char* p; if(n){ for(p = s + n - 1; p >= s; --p) if(*p == c) return p; } return 0; }
