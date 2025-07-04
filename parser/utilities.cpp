#include "../lexer/token.h"
#include "utilities.h"
#include <vector>

template <typename... Args>
bool isSameType(TOKEN a, Args... args)
{
    std::vector<TOKEN> vec{args...};
    for (auto it : vec)
        if (it == a)
            return true;
    return false;
}