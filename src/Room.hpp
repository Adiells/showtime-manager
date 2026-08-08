#ifndef ROOM_HPP
#define ROOM_HPP

class Room {
private:
    int id_;
    int rows_;
    int columns_;

public:
    // Construtor padrao para desserializacao JSON
    Room() : id_(0), rows_(0), columns_(0) {}

    Room(int id, int rows, int columns);

    int get_id() const;
    int get_rows() const;
    int get_columns() const;

    // Logica real: calcula a capacidade total da sala
    int calculate_total_capacity() const;

    // Operador de igualdade para comparacao em testes de round-trip (Q4)
    bool operator==(const Room& other) const {
        return id_ == other.id_
            && rows_ == other.rows_
            && columns_ == other.columns_;
    }
};

#endif
