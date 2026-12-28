void sub_140908ba0(void *);
void cleanup(void *);

extern "C" void sub_140908c30(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140908ba0(p);
}
