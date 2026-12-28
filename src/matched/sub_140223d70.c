void sub_140223d90(void *);
void cleanup(void *);

extern "C" void sub_140223d70(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140223d90(p);
}
