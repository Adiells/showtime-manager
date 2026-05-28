#include "Room.hpp"
#include <iostream>

Room::Room(int id, int rows, int columns)
    : id_(id), rows_(rows), columns_(columns) {
    // Log de construcao (Teste 2)
    std::cout << "[Construtor] Sala " << id_ << " criada (" << rows_ << "x" << columns_ << ").\n";
}

int Room::get_id() const { return id_; }
int Room::get_rows() const { return rows_; }
int Room::get_columns() const { return columns_; }

int Room::calculate_total_capacity() const {
    return rows_ * columns_;
}
