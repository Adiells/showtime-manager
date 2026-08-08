#ifndef REGISTRY_HPP
#define REGISTRY_HPP

#include "concepts.hpp"
#include <algorithm>
#include <optional>
#include <vector>

// Template generico reutilizavel (Q1-A):
// Registro tipado que gerencia colecoes de entidades do dominio.
// Restringido pelo concept registrable (Q1-C/D), aceitando apenas
// tipos que possuam get_title() const -> string.
// Instanciado com Movie e StandardTicket no main().
template <registrable T>
class registry {
    std::vector<T> items_;

public:
    // Adiciona um item ao registro
    void add(T item) { items_.push_back(std::move(item)); }

    // Acesso por indice com verificacao de limites
    const T& at(std::size_t i) const { return items_.at(i); }

    // Numero de itens registrados
    std::size_t size() const { return items_.size(); }

    // Busca generica por predicado, retornando optional (Q2-B):
    // Retorna std::nullopt quando nao encontrar, em vez de ponteiro nulo ou excecao
    template <typename Predicate>
    std::optional<T> find_by(Predicate pred) const {
        auto it = std::find_if(items_.begin(), items_.end(), pred);
        if (it != items_.end()) {
            return *it;
        }
        return std::nullopt;
    }

    // Iteradores para suportar range-based for e pipelines de ranges (Q1-E)
    auto begin() const { return items_.begin(); }
    auto end() const { return items_.end(); }

    // Acesso direto ao vetor interno (somente leitura)
    const std::vector<T>& items() const { return items_; }
};

#endif
