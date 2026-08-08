#ifndef CONCEPTS_HPP
#define CONCEPTS_HPP

#include <concepts>
#include <string>

// Concept registrable: exige que o tipo possua get_title() const -> string.
// Utilizado para restringir o template registry<T>, garantindo que apenas
// tipos com identificacao textual possam ser registrados.
template <typename T>
concept registrable = requires(const T& t) {
    { t.get_title() } -> std::convertible_to<std::string>;
};

// Concept priceable: exige que o tipo possua calculate_price() const -> double.
// Utilizado para restringir funcoes genericas de calculo financeiro,
// garantindo que apenas tipos com preco possam ser somados.
template <typename T>
concept priceable = requires(const T& t) {
    { t.calculate_price() } -> std::convertible_to<double>;
};

// Funcao generica restringida pelo concept priceable.
// Calcula a receita total de uma colecao de itens com preco.
// Se o tipo T nao satisfizer priceable, o compilador emite
// um erro claro citando o concept, nao um erro obscuro de template.
template <priceable T>
double total_revenue(const std::vector<T>& items) {
    double sum = 0.0;
    for (const auto& item : items) {
        sum += item.calculate_price();
    }
    return sum;
}

#endif
