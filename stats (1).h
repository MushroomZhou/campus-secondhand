#ifndef STATS_H
#define STATS_H

#include <string>
#include "item.h"

int countByStatus(Node* head, int status);
int countByCategory(Node* head, const std::string& category);
double sumPrice(Node* head);
void showStatistics(Node* head);

#endif // STATS_H
