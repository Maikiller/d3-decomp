void sub_140851c10(void *);
void cleanup(void *);

extern "C" void sub_140439780(void *p)
{
    try { } catch (...) { cleanup(p); throw; }
    sub_140851c10(p);
}
