void sub_140a61ba0(void *);
void cleanup(void *);

extern "C" void sub_140a619d0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140a61ba0(p);
}
