void sub_140e01fb0(void *);
void cleanup(void *);

extern "C" void sub_140e03700(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140e01fb0(p);
}
