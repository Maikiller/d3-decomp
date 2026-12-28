void sub_140e02cb0(void *);
void cleanup(void *);

extern "C" void sub_140e02600(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140e02cb0(p);
}
