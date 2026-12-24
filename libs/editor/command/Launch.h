#pragma once

#include <string>

// Starts a program that carries on by itself, holding on to nothing of this one's. Otherwise whoever reads what this one
// prints would go on waiting until that one had closed too.
[[nodiscard]] bool launch(const std::string& program, const std::string& argument);
