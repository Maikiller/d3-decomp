void sub_140a61c10(void *);
void cleanup(void *);

extern "C" void sub_140a61c70(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140a61c10(p);
}
