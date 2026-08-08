#ifndef SERIALIZATION_HPP
#define SERIALIZATION_HPP

#include "Movie.hpp"
#include "Room.hpp"
#include "Ticket.hpp"
#include <nlohmann/json.hpp>
#include <memory>
#include <vector>

using json = nlohmann::json;

// Estado completo do cinema para persistencia (Q4-A)
struct cinema_state {
    std::vector<Movie> movies;
    std::vector<Room> rooms;

    bool operator==(const cinema_state& other) const {
        return movies == other.movies && rooms == other.rooms;
    }
};

// Serializacao nao-intrusiva para Movie (Q4-A)
inline void to_json(json& j, const Movie& m) {
    j = json{
        {"type", "Movie"},
        {"title", m.get_title()},
        {"duration_minutes", m.get_duration_minutes()},
        {"rating_age", m.get_rating_age()}
    };
}

inline void from_json(const json& j, Movie& m) {
    m = Movie{
        j.at("title").get<std::string>(),
        j.at("duration_minutes").get<int>(),
        j.at("rating_age").get<int>()
    };
}

// Serializacao nao-intrusiva para Room (Q4-A)
inline void to_json(json& j, const Room& r) {
    j = json{
        {"type", "Room"},
        {"id", r.get_id()},
        {"rows", r.get_rows()},
        {"columns", r.get_columns()}
    };
}

inline void from_json(const json& j, Room& r) {
    r = Room{
        j.at("id").get<int>(),
        j.at("rows").get<int>(),
        j.at("columns").get<int>()
    };
}

// Serializacao do estado completo com versionamento (Q4-B)
inline void to_json(json& j, const cinema_state& state) {
    j = json{
        {"version", 1},
        {"movies", state.movies},
        {"rooms", state.rooms}
    };
}

inline void from_json(const json& j, cinema_state& state) {
    // Trata por versao (com espaco para evolucao futura)
    int version = j.at("version").get<int>();
    if (version == 1) {
        state.movies = j.at("movies").get<std::vector<Movie>>();
        state.rooms = j.at("rooms").get<std::vector<Room>>();
    }
    // Versoes futuras podem ser tratadas aqui com else if
}

#endif
