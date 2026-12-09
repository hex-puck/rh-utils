#ifndef RH_UTILS_IN_RANGE_H
#define RH_UTILS_IN_RANGE_H

#include <limits>
#include <type_traits>

namespace rh_utils {
namespace meta {
namespace detail {
template <typename T, typename U> struct to_same_type : std::is_same<T, U> {};

// Compare value bits because bool can occupy more than one bit in storage.
template <typename T, typename U>
struct ui_to_ui_ge
    : std::integral_constant<
          bool, !std::is_same<T, U>::value && std::is_integral<T>::value &&
                    std::is_integral<U>::value && std::is_unsigned<T>::value &&
                    std::is_unsigned<U>::value &&
                    (std::numeric_limits<T>::digits >=
                     std::numeric_limits<U>::digits)> {};

template <typename T, typename U>
struct ui_to_ui_lt
    : std::integral_constant<
          bool, !std::is_same<T, U>::value && std::is_integral<T>::value &&
                    std::is_integral<U>::value && std::is_unsigned<T>::value &&
                    std::is_unsigned<U>::value &&
                    (std::numeric_limits<T>::digits <
                     std::numeric_limits<U>::digits)> {};

template <typename T, typename U>
struct si_to_si_ge
    : std::integral_constant<
          bool, !std::is_same<T, U>::value && std::is_integral<T>::value &&
                    std::is_integral<U>::value && std::is_signed<T>::value &&
                    std::is_signed<U>::value &&
                    (std::numeric_limits<T>::digits >=
                     std::numeric_limits<U>::digits)> {};

template <typename T, typename U>
struct si_to_si_lt
    : std::integral_constant<
          bool, !std::is_same<T, U>::value && std::is_integral<T>::value &&
                    std::is_integral<U>::value && std::is_signed<T>::value &&
                    std::is_signed<U>::value &&
                    (std::numeric_limits<T>::digits <
                     std::numeric_limits<U>::digits)> {};

template <typename T, typename U>
struct si_to_ui_ge
    : std::integral_constant<
          bool, !std::is_same<T, U>::value && std::is_integral<T>::value &&
                    std::is_integral<U>::value && std::is_unsigned<T>::value &&
                    std::is_signed<U>::value &&
                    (std::numeric_limits<T>::digits >=
                     std::numeric_limits<U>::digits)> {};

template <typename T, typename U>
struct si_to_ui_lt
    : std::integral_constant<
          bool, !std::is_same<T, U>::value && std::is_integral<T>::value &&
                    std::is_integral<U>::value && std::is_unsigned<T>::value &&
                    std::is_signed<U>::value &&
                    (std::numeric_limits<T>::digits <
                     std::numeric_limits<U>::digits)> {};

template <typename T, typename U>
struct ui_to_si_ge
    : std::integral_constant<
          bool, !std::is_same<T, U>::value && std::is_integral<T>::value &&
                    std::is_integral<U>::value && std::is_signed<T>::value &&
                    std::is_unsigned<U>::value &&
                    (std::numeric_limits<T>::digits >=
                     std::numeric_limits<U>::digits)> {};

template <typename T, typename U>
struct ui_to_si_lt
    : std::integral_constant<
          bool, !std::is_same<T, U>::value && std::is_integral<T>::value &&
                    std::is_integral<U>::value && std::is_signed<T>::value &&
                    std::is_unsigned<U>::value &&
                    (std::numeric_limits<T>::digits <
                     std::numeric_limits<U>::digits)> {};
} // namespace detail

/**
 *  @brief judge is or not in_range when same type
 *  @tparam T target type
 *  @tparam U original type
 */
template <typename T, typename U>
constexpr std::enable_if_t<detail::to_same_type<T, U>::value, bool>
in_range(U /*v*/) noexcept {
  return true;
}

/**
 *  @brief judge is or not in_range between unsigned integer type
 *  @note enabled when the target has at least as many value bits as the source
 *  @tparam T target type, should be unsigned integer type
 *  @tparam U original type, should be unsigned integer type
 */
template <typename T, typename U>
constexpr std::enable_if_t<detail::ui_to_ui_ge<T, U>::value, bool>
in_range(U /*v*/) noexcept {
  static_assert(std::numeric_limits<T>::lowest() <=
                    std::numeric_limits<U>::lowest(),
                "should be true");
  static_assert(std::numeric_limits<U>::max() <= std::numeric_limits<T>::max(),
                "should be true");
  return true;
}

/**
 *  @brief judge is or not in_range between unsigned integer type
 *  @note enabled when the target has fewer value bits than the source
 *  @tparam T target type, should be unsigned integer type
 *  @tparam U original type, should be unsigned integer type
 */
template <typename T, typename U>
constexpr std::enable_if_t<detail::ui_to_ui_lt<T, U>::value, bool>
in_range(U v) noexcept {
  static_assert(std::numeric_limits<T>::lowest() <=
                    std::numeric_limits<U>::lowest(),
                "should be true");
  return v <= std::numeric_limits<T>::max();
}

/**
 *  @brief judge is or not in_range between signed integer type
 *  @note enabled when the target has at least as many value bits as the source
 *  @tparam T target type, should be signed integer type
 *  @tparam U original type, should be signed integer type
 */
template <typename T, typename U>
constexpr std::enable_if_t<detail::si_to_si_ge<T, U>::value, bool>
in_range(U /*v*/) noexcept {
  static_assert(std::numeric_limits<T>::lowest() <=
                    std::numeric_limits<U>::lowest(),
                "should be true");
  static_assert(std::numeric_limits<U>::max() <= std::numeric_limits<T>::max(),
                "should be true");
  return true;
}

/**
 *  @brief judge is or not in_range between signed integer type
 *  @note enabled when the target has fewer value bits than the source
 *  @tparam T target type, should be signed integer type
 *  @tparam U original type, should be signed integer type
 */
template <typename T, typename U>
constexpr std::enable_if_t<detail::si_to_si_lt<T, U>::value, bool>
in_range(U v) noexcept {
  return std::numeric_limits<T>::lowest() <= v &&
         v <= std::numeric_limits<T>::max();
}

/**
 *  @brief judge is or not in_range when signed to unsigned
 *  @note enabled when the target has at least as many value bits as the source
 *  @tparam T target type, should be unsigned integer type
 *  @tparam U original type, should be signed integer type
 */
template <typename T, typename U>
constexpr std::enable_if_t<detail::si_to_ui_ge<T, U>::value, bool>
in_range(U v) noexcept {
  return v >= 0;
}

/**
 *  @brief judge is or not in_range when signed to unsigned
 *  @note enabled when the target has fewer value bits than the source
 *  @tparam T target type, should be unsigned integer type
 *  @tparam U original type, should be signed integer type
 */
template <typename T, typename U>
constexpr std::enable_if_t<detail::si_to_ui_lt<T, U>::value, bool>
in_range(U v) noexcept {
  return v >= 0 && v <= static_cast<U>(std::numeric_limits<T>::max());
}

/**
 *  @brief judge is or not in_range when unsigned to signed
 *  @note enabled when the target has at least as many value bits as the source
 *  @tparam T target type, should be signed integer type
 *  @tparam U original type, should be unsigned integer type
 */
template <typename T, typename U>
constexpr std::enable_if_t<detail::ui_to_si_ge<T, U>::value, bool>
in_range(U /*v*/) noexcept {
  return true;
}

/**
 *  @brief judge is or not in_range when unsigned to signed
 *  @note enabled when the target has fewer value bits than the source
 *  @tparam T target type, should be signed integer type
 *  @tparam U original type, should be unsigned integer type
 */
template <typename T, typename U>
constexpr std::enable_if_t<detail::ui_to_si_lt<T, U>::value, bool>
in_range(U v) noexcept {
  return v <= static_cast<U>(std::numeric_limits<T>::max());
}
} // namespace meta
} // namespace rh_utils

#endif // RH_UTILS_IN_RANGE_H
