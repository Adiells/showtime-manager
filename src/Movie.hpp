#ifndef MOVIE_HPP
#define MOVIE_HPP

#include "counted.hpp"
#include <string>

// Movie herda de counted<Movie> via CRTP (Q1-B):
// Contagem estatica de instancias vivas sem custo de vtable.
class Movie : public counted<Movie> {
private:
    std::string title_;
    int duration_minutes_;
    int rating_age_;

public:
    // Construtor padrao para desserializacao JSON
    Movie() : title_(""), duration_minutes_(0), rating_age_(0) {}

    // Construtor com lista de inicializacao
    Movie(const std::string& title, int duration_minutes, int rating_age);
    
    // Destrutor explicito com efeito observavel
    ~Movie();

    // Getters const
    std::string get_title() const;
    int get_duration_minutes() const;
    int get_rating_age() const;

    // Logica real: calcula o preco base com base na duracao e classificacao
    double calculate_base_price() const;

    // Operador de igualdade para comparacao em testes de round-trip (Q4)
    bool operator==(const Movie& other) const {
        return title_ == other.title_
            && duration_minutes_ == other.duration_minutes_
            && rating_age_ == other.rating_age_;
    }
};

#endif
