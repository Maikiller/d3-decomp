void sub_140b7c130(void *);
void cleanup(void *);

extern "C" void sub_140b7c140(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140b7c130(p);
}
