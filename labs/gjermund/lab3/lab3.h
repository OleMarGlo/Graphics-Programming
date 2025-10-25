//
// Created by gjermund on 10/22/25.
//

#ifndef PROG2002_LAB3_H
#define PROG2002_LAB3_H
#include "GLFWApplication.h"


class lab3 : public GLFWApplication
{
public:
    lab3(const std::string& name, const std::string& version): GLFWApplication(name, version){}
    unsigned Run() const override;
};


#endif //PROG2002_LAB3_H