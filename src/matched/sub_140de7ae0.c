void sub_140984bb0(void *);
void cleanup(void *);

extern "C" void sub_140de7ae0(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140984bb0(p);
}
