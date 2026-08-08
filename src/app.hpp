#ifndef APP_HPP
#define APP_HPP

#include "Movie.hpp"
#include "Room.hpp"
#include "domain_error.hpp"
#include "repository.hpp"
#include <vector>
#include <string>

// Classe de alto nivel que orquestra a logica de negocio do cinema (Q4-C).
// Depende da abstracao repository, recebida por injecao no construtor (DIP).
// Nenhuma dependencia concreta de infraestrutura (arquivo, rede, etc.).
class showtime_app {
    repository& repo_;
    cinema_state state_;

public:
    // Injecao de dependencia: recebe a abstracao, nao a concreta
    explicit showtime_app(repository& repo) : repo_(repo) {}

    // Adiciona um filme ao catalogo, validando dados (pode lancar invalid_movie_error)
    void add_movie(const Movie& movie) {
        validate_movie(movie);
        state_.movies.push_back(movie);
    }

    // Adiciona uma sala ao catalogo
    void add_room(const Room& room) {
        state_.rooms.push_back(room);
    }

    // Remove um filme pelo indice
    bool remove_movie(std::size_t index) {
        if (index >= state_.movies.size()) return false;
        state_.movies.erase(state_.movies.begin() + static_cast<long>(index));
        return true;
    }

    // Calcula a receita total de todos os filmes (soma dos precos base)
    double calculate_total_revenue() const {
        double total = 0.0;
        for (const auto& m : state_.movies) {
            total += m.calculate_base_price();
        }
        return total;
    }

    // Persiste o estado via repositorio injetado
    void save() { repo_.save(state_); }

    // Carrega o estado via repositorio injetado
    void load() { state_ = repo_.load(); }

    // Acesso de leitura ao estado
    const std::vector<Movie>& movies() const { return state_.movies; }
    const std::vector<Room>& rooms() const { return state_.rooms; }
    const cinema_state& state() const { return state_; }

private:
    // Validacao de filme (lanca excecao se invalido)
    static void validate_movie(const Movie& movie) {
        if (movie.get_title().empty()) {
            throw invalid_movie_error("titulo vazio");
        }
        if (movie.get_duration_minutes() <= 0) {
            throw invalid_movie_error("duracao deve ser positiva");
        }
    }
};

#endif
