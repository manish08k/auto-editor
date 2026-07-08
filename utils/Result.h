#pragma once
#include <string>
#include <variant>
#include <utility>

namespace hs {

// Lightweight Result<T> so engine code fails explicitly instead of throwing
// across module boundaries. Every public engine API returns one of these.
//
// Constructed via std::in_place_index rather than relying on the compiler
// to pick an overload by argument type — that breaks when T is itself
// std::string (e.g. Result<std::string>), since Ok(std::string) and
// Err(std::string) would otherwise be indistinguishable overloads.
template <typename T>
class Result {
public:
    static Result Ok(T value) { return Result(std::in_place_index<0>, std::move(value)); }
    static Result Err(std::string message) { return Result(std::in_place_index<1>, std::move(message)); }

    bool isOk() const { return m_data.index() == 0; }
    bool isErr() const { return !isOk(); }

    const T& value() const { return std::get<0>(m_data); }
    T& value() { return std::get<0>(m_data); }
    const std::string& error() const { return std::get<1>(m_data); }

private:
    Result(std::in_place_index_t<0>, T v) : m_data(std::in_place_index<0>, std::move(v)) {}
    Result(std::in_place_index_t<1>, std::string e) : m_data(std::in_place_index<1>, std::move(e)) {}
    std::variant<T, std::string> m_data;
};

} // namespace hs
