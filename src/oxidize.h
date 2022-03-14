#ifndef OXIDIZE_H
#define OXIDIZE_H
#include <optional>
#include <variant>
#include <cstdint>
#include <tl/expected.hpp>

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
using Result = tl::expected<R, E>;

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

template<typename Fn>
concept DeferFn = requires(Fn f) {
    { f() } -> std::same_as<void>;
};

template<DeferFn Fn>
class Defer{
public:
    inline explicit Defer(Fn&& f) : f{std::move(f)} {};
    inline ~Defer(){
        f();
    };
private:
    Fn f;
};

#define defer(expr) Defer deferName##__LINE__{[&](){expr;}}

#define TRY(ident) if (ident) (ident)

#endif //OXIDIZE_H
