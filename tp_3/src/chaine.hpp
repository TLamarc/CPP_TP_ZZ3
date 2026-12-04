#ifndef chaine_hpp
#define chaine_hpp

#include <demangle.hpp>
#include <iostream>
#include <exception>
#include <string>


class ExceptionChaine : public std::exception {
private:
    std::string message;
public:
    ExceptionChaine(const std::string& type);
    const char* what() const noexcept override;
};

template <typename T>
std::string chaine(const T& x) {
    throw ExceptionChaine(demangle(typeid(x).name()));
}

std::string chaine(const std::string& x);
std::string chaine(const int& x);
std::string chaine(const double& x);

template<typename T, typename... Args>
std::string chaine(const T& x, const Args&... args) {
    return chaine(x) + " " + chaine(args...);
}

template<typename T, std::size_t... Is>
std::string chaine_tuple(const T& t, std::index_sequence<Is...>) {
    return chaine(std::get<Is>(t)...);
}


template<typename... Args>
std::string chaine(const std::tuple<Args...>& t) {
    return chaine_tuple(t, std::make_index_sequence<sizeof...(Args)>{});
}


#endif