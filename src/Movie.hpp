#ifndef MOVIE_HPP
#define MOVIE_HPP

#include <string>

class Movie {
private:
    std::string title_;
    int duration_minutes_;
    int rating_age_;

public:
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
};

#endif
