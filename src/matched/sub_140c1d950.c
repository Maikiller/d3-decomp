#include <string.h>
extern char* F(char*, const char*, size_t);
size_t f(char* d, size_t n, const char* s){ size_t len=strlen(s?s:(s="{null}")); if(n) *F(d,s,n-1<len?n-1:len)=0; return len; }
