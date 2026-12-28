void sub_140253130(void *);
void cleanup(void *);

extern "C" void sub_140253110(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140253130(p);
}
