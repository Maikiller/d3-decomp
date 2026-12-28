void sub_140bc4480(void *);
void cleanup(void *);

extern "C" void sub_140bc4490(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140bc4480(p);
}
