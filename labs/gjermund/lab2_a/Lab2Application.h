//
// Created by gjermund on 10/1/25.
//
#pragma once

#include "GLFWApplication.h"
#include <string>

class Lab2Application : public GLFWApplication
{
public:
    Lab2Application(const std::string& name, const std::string& version)
        : GLFWApplication(name, version) {}

    unsigned Run() const override;
    // Add other overrides as needed
};