#ifndef ROOM_HPP
#define ROOM_HPP

class Room {
private:
    int id_;
    int rows_;
    int columns_;

public:
    Room(int id, int rows, int columns);

    int get_id() const;
    int get_rows() const;
    int get_columns() const;

    // Logica real: calcula a capacidade total da sala
    int calculate_total_capacity() const;
};

#endif
