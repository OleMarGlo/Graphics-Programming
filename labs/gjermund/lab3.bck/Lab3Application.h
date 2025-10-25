//
// Created by gjermund on 10/5/25.
//

#ifndef PROG2002_LAB3APPLICATION_H
#define PROG2002_LAB3APPLICATION_H
#include "GLFWApplication.h"


class Lab3Application : public GLFWApplication
{
public:
    Lab3Application(const std::string& name, const std::string& version)
        : GLFWApplication(name, version) {}

    unsigned Run() const override;
    // Add other overrides as needed
};


#endif //PROG2002_LAB3APPLICATION_H