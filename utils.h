#ifndef UTILS_H
#define UTILS_H
#include <ctime>
#include <string>
std::string get_input();
int positive_int(const std::string& s);
int time_left(std::time_t end_time);
void clean_field(std::string& s);
bool is_six_digit_id(const std::string& s);
#endif
