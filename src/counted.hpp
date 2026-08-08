#ifndef COUNTED_HPP
#define COUNTED_HPP

// CRTP (Curiously Recurring Template Pattern):
// Mixin de contagem estatica de instancias vivas, sem custo de vtable.
// Cada classe derivada que herdar de counted<Derived> tera seu proprio
// contador independente, resolvido em tempo de compilacao.
template <typename Derived>
class counted {
    static inline int count_ = 0;

public:
    counted() { ++count_; }
    ~counted() { --count_; }

    // Copias e movimentacoes tambem devem manter a contagem correta
    counted(const counted&) { ++count_; }
    counted(counted&&) noexcept { ++count_; }
    counted& operator=(const counted&) = default;
    counted& operator=(counted&&) noexcept = default;

    // Retorna quantas instancias do tipo Derived estao vivas
    static int alive() { return count_; }
};

#endif
