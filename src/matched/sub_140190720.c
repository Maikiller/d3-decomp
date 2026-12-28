struct T { char pad[0x14]; int t[3][0x2c]; };
extern T* G;
int f(int i, int fl){ __int64 a; if (fl & 1) { a = 1; } else { a = 0; if (fl & 2) a = 2; } return *(int*)((char*)G + 0x14 + 4*(a*0x2c + i)); }
