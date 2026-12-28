void sub_140f2b320(void *);
void cleanup(void *);

extern "C" void sub_140ecb550(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140f2b320(p);
}
