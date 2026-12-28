#pragma code_seg(".x")
struct Str { char *p; unsigned long long size; unsigned long long res; char buf[16];
  Str() { size = 0; p = buf; res = 0x800000000000000full; buf[0] = 0; } ~Str(); };
struct sub_140ebe390 { void *a; int id; Str s; unsigned short w; Str t; int z; sub_140ebe390(); };
#pragma code_seg()
sub_140ebe390::sub_140ebe390() : a(0), id(-1), w(0), z(0) {}
