void sub_140528050(void *);
void cleanup(void *);

extern "C" void sub_140528510(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140528050(p);
}
