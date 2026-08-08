#ifndef DOMAIN_ERROR_HPP
#define DOMAIN_ERROR_HPP

#include <stdexcept>
#include <string>

// Hierarquia de excecoes propria do dominio (Q2-A).
// Base que herda de std::runtime_error, permitindo captura generica
// de qualquer erro do dominio de cinema com um unico catch.

// Classe base para todos os erros do dominio Showtime Manager
class showtime_error : public std::runtime_error {
public:
    using std::runtime_error::runtime_error; // herda o construtor
};

// Lancada quando um filme e invalido (titulo vazio, duracao negativa, etc.)
class invalid_movie_error : public showtime_error {
public:
    explicit invalid_movie_error(const std::string& msg)
        : showtime_error{"filme invalido: " + msg} {}
};

// Lancada quando se tenta reservar um assento ja ocupado ou fora dos limites
class seat_reservation_error : public showtime_error {
public:
    explicit seat_reservation_error(const std::string& msg)
        : showtime_error{"erro de reserva: " + msg} {}
};

#endif
