#ifndef MAIN_WINDOW_HPP
#define MAIN_WINDOW_HPP

#include "app.hpp"
#include <QMainWindow>
#include <QTableWidget>
#include <QLineEdit>
#include <QSpinBox>
#include <QLabel>

// Janela principal da interface grafica (Q6-A/B).
// Camada fina: nenhuma regra de negocio aqui.
// Todas as operacoes delegam para showtime_app (que usa DIP via repository).
class main_window : public QMainWindow {
    Q_OBJECT

public:
    explicit main_window(showtime_app& app, QWidget* parent = nullptr);

private slots:
    // Slots conectados aos botoes
    void on_add_movie();
    void on_remove_movie();
    void on_calculate_revenue();
    void on_save();
    void on_load();

private:
    // Atualiza a tabela com os dados atuais do app
    void refresh_table();

    showtime_app& app_; // referencia injetada (sem regra de negocio na GUI)

    // Widgets da interface
    QTableWidget* table_;
    QLineEdit* title_input_;
    QSpinBox* duration_input_;
    QSpinBox* rating_input_;
    QLabel* status_label_;
};

#endif
