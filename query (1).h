#ifndef QUERY_H
#define QUERY_H

#include <string>
#include "item.h"

int queryAll(Node* head);
int queryById(Node* head, int id);
int queryByName(Node* head, const std::string& keyword);
int queryByCategory(Node* head, const std::string& category);
int queryByPrice(Node* head, double price);
int queryByPriceRange(Node* head, double low, double high);
int queryBySeller(Node* head, const std::string& seller);
int queryByCondition(Node* head, const std::string& condition);
int queryByStatus(Node* head, int status);
int queryByDate(Node* head, const std::string& date);

#endif // QUERY_H
