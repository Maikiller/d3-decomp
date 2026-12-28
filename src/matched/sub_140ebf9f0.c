struct MS { const char *src, *begin, *end;
  char Peek() const { return src == end ? '\0' : *src; }
  char Take() { return src == end ? '\0' : *src++; } };
struct W { MS *is; char Peek() const { return is->Peek(); } char Take() { return is->Take(); } };
struct Rd { char p[0x30]; int code; int pad; unsigned long long off; };
extern "C" unsigned sub_140ebf9f0(Rd *self, W &s, unsigned long long off)
{
    unsigned cp = 0;
    for (int i = 0; i < 4; i++) {
        char c = s.Peek();
        cp <<= 4;
        cp += (unsigned)c;
        if (c >= '0' && c <= '9') cp -= '0';
        else if (c >= 'A' && c <= 'F') cp -= 'A' - 10;
        else if (c >= 'a' && c <= 'f') cp -= 'a' - 10;
        else { self->code = 8; self->off = off; return 0; }
        s.Take();
    }
    return cp;
}
