int sub_140c54af0(const char* p, const char** end){ int a = p[0] - '0'; const char* q = p + 1; if((unsigned char)(*q - '0') <= 9){ *end = p + 2; return *q + a * 10 - '0'; } *end = q; return a; }
