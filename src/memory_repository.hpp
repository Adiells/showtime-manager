#ifndef MEMORY_REPOSITORY_HPP
#define MEMORY_REPOSITORY_HPP

#include "repository.hpp"

// Implementacao de teste: persiste o estado apenas em memoria (Q4-D).
// Nenhum arquivo e criado, nenhum efeito colateral ocorre.
// Ideal para testes automatizados que exercitam a logica de negocio
// sem tocar o disco.
class memory_repository : public repository {
    cinema_state stored_state_;
    bool has_data_ = false;

public:
    void save(const cinema_state& state) override {
        stored_state_ = state;
        has_data_ = true;
    }

    cinema_state load() override {
        return stored_state_;
    }

    // Auxiliar para verificar se dados foram salvos
    bool has_data() const { return has_data_; }
};

#endif
