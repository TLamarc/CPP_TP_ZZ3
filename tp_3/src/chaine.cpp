#include "chaine.hpp"

ExceptionChaine::ExceptionChaine(const std::string& type) {
        message = "Conversion en chaine impossible pour '" + type + "'";
    }

const char* ExceptionChaine::what() const noexcept {
    return message.c_str();
}

std::string chaine(const std::string& x){
    return x;
}
std::string chaine(const int& x){
    return std::to_string(x);
}
std::string chaine(const double& x){
    return std::to_string(x);
}