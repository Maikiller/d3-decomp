struct Val { void* a; void* b; void* c; };
struct Node { Node* next; void* key; void* k2; void* obj; };
struct It { Node* where; Node** prev; };
struct List { void* a; void* b; __int64 size; void find(It*, void**); };
extern List* G;
void dtor(void*);
void mfree(void*);
void f(void* key){
  List* l = G;
  if (l) {
    It it;
    l->find(&it, &key);
    if (it.where) {
      Node** prev = it.prev;
      Node* n = *prev;
      while (n) {
        if (n == it.where) {
          Node* nx = n->next;
          void** v = (void**)&n->key;
          if (v[2]) dtor(v[2]);
          mfree(n);
          *prev = nx;
          l->size--;
          return;
        }
        prev = (Node**)n;
        n = n->next;
      }
    }
  }
}
