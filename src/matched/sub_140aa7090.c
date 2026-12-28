void sub_140aa7230(void *);
void cleanup(void *);

extern "C" void sub_140aa7090(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140aa7230(p);
}
