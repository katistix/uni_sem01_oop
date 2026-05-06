//
// Created by paultal on 02.04.2026.
//

#ifndef LAB07_REPOSITORYEXCEPTION_H
#define LAB07_REPOSITORYEXCEPTION_H

#include <exception>
#include <string>

class RepositoryException : public std::exception
{
public:
    std::string message;
    explicit RepositoryException(std::string msg) : message(std::move(msg)) {}
    [[nodiscard]] const char* what() const noexcept override
    {
        return message.c_str();
    }
};

#endif //LAB07_REPOSITORYEXCEPTION_H
