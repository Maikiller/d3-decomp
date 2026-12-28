struct S{unsigned char f; void* p; unsigned n;};
unsigned char sub_140c58ed0(struct S* s){ if(s && (s->f & 1) && s->p && s->n > 0) return 1; return 0; }
