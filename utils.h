#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <vector>

std::string toLower(const std::string& s);
std::string removePunctuation(const std::string& s);
std::vector<std::string> tokenize(const std::string& text);

#endif