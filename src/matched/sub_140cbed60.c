// unlink of an intrusive list node at b+0x428 (left pointing to itself). flags: /O2 /GS-
typedef struct Node { struct Node* next; struct Node* prev; } Node;
int sub_140cbed60(void* a, char* b){
  Node* n = (Node*)(b + 0x428);
  n->prev->next = n->next;
  n->next->prev = n->prev;
  n->prev = n;
  n->next = n;
  return 0;
}
