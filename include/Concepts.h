#pragma once

#include <cstddef>
#include <concepts>
#include <functional>
#include <string>

template <typename T>
concept Hashable = requires (T t)
{
    { std::hash<T>{}(t) } -> std::convertible_to<std::size_t>;
};
