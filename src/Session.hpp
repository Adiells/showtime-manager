#ifndef SESSION_HPP
#define SESSION_HPP

#include "Movie.hpp"
#include "Room.hpp"
#include <vector>
#include <memory>

class Session {
private:
    std::shared_ptr<const Movie> movie_; // Posse compartilhada: Recurso compartilhado por multiplas sessoes
    Room room_;
    int start_time_minutes_;
    std::vector<std::vector<bool>> seats_; // Matriz de assentos (false = livre, true = ocupado)

public:
    Session(std::shared_ptr<const Movie> movie, const Room& room, int start_time_minutes);
    ~Session(); // Destrutor para demonstrar o efeito do ciclo de vida

    int get_start_time_minutes() const;
    int get_end_time_minutes() const;
    std::shared_ptr<const Movie> get_movie() const;
    Room get_room() const; // Assinatura do getter const

    // Logica real: reserva assento validando limites da matriz e ocupacao previa
    bool reserve_seat(int row, int col);
};

#endif
