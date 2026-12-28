void D(void*, unsigned long long);
void F(void*);
void *f(void *s, unsigned int fl) { F(s); if (fl & 1) D(s, 0x3098); return s; }
