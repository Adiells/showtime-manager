#ifndef REPOSITORY_HPP
#define REPOSITORY_HPP

#include "serialization.hpp"

// Abstracao para persistencia do estado do cinema (Q4-C - DIP).
// A classe de alto nivel (showtime_app) depende desta abstracao,
// recebida por injecao no construtor, nao de uma implementacao concreta.
// Isso permite trocar a estrategia de persistencia sem alterar a logica de negocio.
class repository {
public:
    virtual void save(const cinema_state& state) = 0;
    virtual cinema_state load() = 0;
    virtual ~repository() = default;
};

#endif
