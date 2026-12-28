typedef struct { unsigned buf; int pad; const unsigned char* p; const unsigned char* end; int n; int err; } B;
unsigned f(B* b, int need) {
  int n = b->n; unsigned buf = b->buf; const unsigned char* p = b->p; const unsigned char* end = b->end;
  if (n <= 24) { int sh = 32 - n; do { if (p >= end) break; sh -= 8; buf |= (unsigned)*p << sh; n += 8; p++; } while (n <= 24); }
  b->p = p;
  if (need > n) {
    if (p >= end) { b->err = 1; b->n = 0x40000000; return buf; }
    { unsigned v = buf | (*p >> (n & 7)); b->n = n; return v; }
  }
  b->n = n; return buf;
}
