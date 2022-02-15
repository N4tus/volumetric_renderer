#ifndef OXIDIZE_H
#define OXIDIZE_H
#include <variant>
#include <cstdint>

#define let const auto
#define fn auto
using f32 = float;
using f64 = double;
using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using usize = std::uintptr_t;
using i8 = std::int8_t;
using i16 = std::int16_t;
using i32 = std::int32_t;
using i64 = std::int64_t;
using isize = std::intptr_t;

template<typename R, typename E>
using Result = std::variant<R, E>;

template<typename T>
using Option = std::optional<T>;

inline constexpr std::nullopt_t None { std::nullopt_t::_Construct::_Token };

template<class... Ts> struct overloaded : Ts... { using Ts::operator()...; };
template<class... Ts> overloaded(Ts...) -> overloaded<Ts...>;

#define NO_COPY(clazz) \
    clazz(const clazz& o) = delete; \
    clazz(clazz& o) = delete; \
    clazz& operator=(const clazz& o) = delete; \
    clazz& operator=(clazz& o) = delete

/// never pass in a expression, only a variable
#define CHECK(val) if ((val).index() == 1) { return std::get<1>(val); }

#endif //OXIDIZE_H
