void sub_140e02100(void *);
void cleanup(void *);

extern "C" void sub_140e03740(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140e02100(p);
}
