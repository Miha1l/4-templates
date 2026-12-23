#pragma once

#include <iostream>
#include <cstdint>
#include <type_traits>
#include <utility>
#include <string>
#include <string_view>
#include <vector>
#include <list>
#include <tuple>

/**
 * @brief Переменная для определения является ли переданный тип строковым.
 * @tparam T проверяемый тип.
 * 
 * Поддерживаемые строковые типы: std::string, std::string_view, char *, const char *.
 */
template<typename T>
constexpr bool is_string_v = std::disjunction<
    std::is_same<std::decay_t<T>, std::string>,
    std::is_same<std::decay_t<T>, std::string_view>,
    std::is_same<std::decay_t<T>, char *>,
    std::is_same<std::decay_t<T>, const char *>
>::value;

/**
 * @brief Вывод строкового значения.
 * @tparam T строковый тип.
 * @param value значение для печати.
 * 
 * Функция выводит строковое значение в исходном виде.
 */
template<
    typename T,
    std::enable_if_t<is_string_v<T>, bool> = true
>
void print_ip(const T& value) {
    std::cout << value << "\n";
}

/**
 * @brief Типаж для проверки, является ли тип вектором или списком.
 * @tparam T проверяемый тип 
 */
template <typename T>
struct is_vector_or_list : std::false_type {};

/**
 * @brief Специализация is_vector_or_list для std::vector.
 * @tparam T тип элементов вектора.
 * @tparam Alloc аллокатор.
 */
template <typename T, typename Alloc>
struct is_vector_or_list<std::vector<T, Alloc>> : std::true_type {};

/**
 * @brief Специализация is_vector_or_list для std::list.
 * @tparam T тип элементов списка.
 * @tparam Alloc аллокатор.
 */
template <typename T, typename Alloc>
struct is_vector_or_list<std::list<T, Alloc>> : std::true_type {};

/**
 * @brief Переменная для определения, является ли переданный тип вектором или списком.
 * @tparam T проверяемый тип.
 * 
 * Поддерживаемые типы: std::vector, std::list.
 */
template<typename T>
constexpr bool is_vector_or_list_v = is_vector_or_list<T>::value;

/**
 * @brief Вывод элементов std::vector или std::list в формате IP-адреса.
 * @tparam T тип std::vector или std::list.
 * @param value контейнер.
 * 
 * Вывод каждого элемента контейнера через точку (`.`).
 */
template<
    typename T,
    std::enable_if_t<is_vector_or_list_v<T>, bool> = true
>
void print_ip(const T& value) {
    bool print_dot = false;
    for (const auto &elem : value) {
        if (print_dot) {
            std::cout << ".";
        }
        std::cout << elem;
        print_dot = true;
    }
    std::cout << "\n";
}

/**
 * @brief Вывод целого числа в формате IP-адреса.
 * @tparam T целочисленный тип.
 * @param value целочисленное значение.
 * 
 * Вывод каждого байта переданного значения через точку (`.`).
 */
template<
    typename T,
    std::enable_if_t<std::is_integral_v<T>, bool> = true
>
void print_ip(const T& value) {
    using U = std::make_unsigned_t<T>;
    U uvalue = static_cast<U>(value);
    for (std::size_t i = 0; i < sizeof(T); ++i) {
        uint8_t byte = (uvalue >> (8 * (sizeof(T) - 1 - i))) & 0xFF;
        if (i > 0) {
            std::cout << ".";
        }
        std::cout << +byte;
    }
    std::cout << "\n";
}

/**
 * @brief Переменная для проверки идентичности всех переданных типов.
 * @tparam T тип первого элемента.
 * @tparam Args пакет всех остальных типов.
 */
template<typename T, typename... Args>
constexpr bool is_same_types_v = (std::is_same_v<T, Args> && ...);

/**
 * @brief Типаж для проверки, является ли тип однородным кортежом.
 * @tparam T проверяемый тип.
 */
template<typename T>
struct is_homogeneous_tuple : std::false_type {};

/**
 * @brief Специализация is_homogeneous_tuple для пустого std::tuple.
 */
template<>
struct is_homogeneous_tuple<std::tuple<>> : std::true_type {};

/**
 * @brief Специализация is_homogeneous_tuple для std::tuple.
 * @tparam Args типы элементов кортежа.
 */
template<typename... Args>
struct is_homogeneous_tuple<std::tuple<Args...>> : std::bool_constant<is_same_types_v<Args...>> {};

/**
 * @brief Переменная для определения, является ли тип однородным кортежом.
 * @tparam T проверяемый тип.
 * 
 * Однородный кортеж - кортеж, все элементы которого имеют одинаковый тип.
 */
template<typename T>
constexpr bool is_homogeneous_tuple_v = is_homogeneous_tuple<T>::value;

/**
 * @brief Вывод элемента кортежа как часть IP-адреса.
 * @tparam T тип элемента.
 * @param value значение элемента.
 * @param index индекс элемента в кортеже.
 */
template<typename T>
void print_tuple_element(const T &value, std::size_t index) {
    if (index > 0) {
        std::cout << ".";
    }
    std::cout << value;
}

/**
 * @brief Вывод элементов кортежа в формате IP-адреса.
 * @tparam Tuple тип кортежа.
 * @tparam Is пакет индексов элементов кортежа.
 * @param t кортеж.
 * @param безымянный объект std::index_sequence, необходимый для обхода элементов кортежа.
 * 
 * Вывод каждого элемента кортежа через точку (`.`).
 */
template<typename Tuple, std::size_t ...Is>
void print_tuple(const Tuple &t, std::index_sequence<Is...>) {     
    (print_tuple_element(std::get<Is>(t), Is), ...);
    std::cout << "\n";
}

/**
 * @brief Вывод элементов однородного кортежа в формате IP-адреса.
 * @tparam T тип однородного кортежа.
 * @param value однородный кортеж.
 */
template<
    typename T,
    std::enable_if_t<is_homogeneous_tuple_v<T>, bool> = true
>
void print_ip(const T& value) {
    print_tuple(value, std::make_index_sequence<std::tuple_size_v<T>>{});
}