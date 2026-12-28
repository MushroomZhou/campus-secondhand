#ifndef SORT_H
#define SORT_H

#include "item.h"

Node* sortByPrice(Node* head, bool ascending);
Node* sortById(Node* head);
Node* sortByDate(Node* head, bool newestFirst);

#endif // SORT_H
