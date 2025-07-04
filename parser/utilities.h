#pragma once
#include "../lexer/token.h"

template <typename... Args>
bool isSameType(TOKEN a, Args... args);