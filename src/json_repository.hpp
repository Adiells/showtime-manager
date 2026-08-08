#ifndef JSON_REPOSITORY_HPP
#define JSON_REPOSITORY_HPP

#include "repository.hpp"
#include <fstream>
#include <string>

// Implementacao de producao: persiste o estado em arquivo JSON no disco (Q4-D).
class json_repository : public repository {
    std::string file_path_;

public:
    explicit json_repository(std::string path)
        : file_path_(std::move(path)) {}

    void save(const cinema_state& state) override {
        json doc;
        to_json(doc, state);
        std::ofstream file{file_path_};
        file << doc.dump(2);
    }

    cinema_state load() override {
        std::ifstream file{file_path_};
        // Se o arquivo nao existir ou estiver vazio, retorna estado inicial sem erro
        if (!file.is_open() || file.peek() == std::ifstream::traits_type::eof()) {
            return cinema_state{};
        }
        json doc = json::parse(file);
        cinema_state state;
        from_json(doc, state);
        return state;
    }
};

#endif
