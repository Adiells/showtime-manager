#include "main_window.hpp"
#include "domain_error.hpp"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGroupBox>
#include <QPushButton>
#include <QHeaderView>
#include <QMessageBox>
#include <QLabel>

main_window::main_window(showtime_app& app, QWidget* parent)
    : QMainWindow(parent), app_(app) {

    setWindowTitle("Showtime Manager — Gerenciador de Cinema");
    setMinimumSize(820, 600);

    // QSS: Tema escuro limpo, organizado e compativel
    QString style = R"(
        QMainWindow {
            background-color: #1e1e2e;
        }
        QWidget {
            color: #cdd6f4;
            font-size: 13px;
        }
        QGroupBox {
            background-color: #181825;
            border: 1px solid #313244;
            border-radius: 6px;
            margin-top: 12px;
            padding: 15px;
            font-weight: bold;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 10px;
            padding: 0 5px;
            color: #89b4fa;
        }
        QTableWidget {
            background-color: #11111b;
            alternate-background-color: #181825;
            gridline-color: #313244;
            border: 1px solid #313244;
            border-radius: 4px;
            selection-background-color: #89b4fa;
            selection-color: #11111b;
        }
        QHeaderView::section {
            background-color: #181825;
            color: #89b4fa;
            font-weight: bold;
            padding: 6px;
            border: 1px solid #313244;
        }
        QLineEdit, QSpinBox {
            background-color: #11111b;
            border: 1px solid #45475a;
            border-radius: 4px;
            padding: 5px 8px;
            color: #cdd6f4;
        }
        QLineEdit:focus, QSpinBox:focus {
            border: 1px solid #89b4fa;
        }
        QPushButton {
            background-color: #313244;
            color: #cdd6f4;
            border: 1px solid #45475a;
            border-radius: 4px;
            padding: 6px 14px;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: #45475a;
        }
        QPushButton:pressed {
            background-color: #585b70;
        }
        QPushButton#add_btn {
            background-color: #89b4fa;
            color: #11111b;
            border: none;
        }
        QPushButton#add_btn:hover {
            background-color: #b4befe;
        }
        QPushButton#remove_btn {
            background-color: #f38ba8;
            color: #11111b;
            border: none;
        }
        QPushButton#remove_btn:hover {
            background-color: #eba0ac;
        }
        QLabel#status_label {
            background-color: #181825;
            border: 1px solid #313244;
            border-radius: 4px;
            padding: 8px 12px;
            color: #89b4fa;
            font-weight: bold;
        }
    )";
    setStyleSheet(style);

    // Widget central
    auto* central = new QWidget(this);
    setCentralWidget(central);

    auto* main_layout = new QVBoxLayout(central);
    main_layout->setSpacing(12);
    main_layout->setContentsMargins(12, 12, 12, 12);

    // --- Grupo: Tabela de filmes ---
    auto* table_group = new QGroupBox("Catálogo de Filmes", this);
    auto* table_layout = new QVBoxLayout(table_group);
    table_layout->setContentsMargins(10, 15, 10, 10);

    table_ = new QTableWidget(0, 4, this);
    table_->setHorizontalHeaderLabels({"Título", "Duração (min)", "Classificação Etária", "Preço Base (R$)"});
    table_->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    table_->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    table_->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    table_->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    table_->setSelectionBehavior(QAbstractItemView::SelectRows);
    table_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table_->setAlternatingRowColors(true);
    table_layout->addWidget(table_);

    main_layout->addWidget(table_group, 1);

    // --- Grupo: Adicionar filme ---
    auto* input_group = new QGroupBox("Adicionar Novo Filme", this);
    auto* input_layout = new QHBoxLayout(input_group);
    input_layout->setContentsMargins(10, 15, 10, 10);
    input_layout->setSpacing(8);

    auto* lbl_title = new QLabel("Título:", this);
    title_input_ = new QLineEdit(this);
    title_input_->setPlaceholderText("Ex: Interstellar");

    auto* lbl_duration = new QLabel("Duração:", this);
    duration_input_ = new QSpinBox(this);
    duration_input_->setRange(1, 600);
    duration_input_->setValue(120);
    duration_input_->setSuffix(" min");

    auto* lbl_rating = new QLabel("Idade Mínima:", this);
    rating_input_ = new QSpinBox(this);
    rating_input_->setRange(0, 18);
    rating_input_->setValue(12);
    rating_input_->setSuffix(" anos");

    auto* add_btn = new QPushButton("Adicionar Filme", this);
    add_btn->setObjectName("add_btn");
    connect(add_btn, &QPushButton::clicked, this, &main_window::on_add_movie);

    input_layout->addWidget(lbl_title);
    input_layout->addWidget(title_input_, 2);
    input_layout->addWidget(lbl_duration);
    input_layout->addWidget(duration_input_, 1);
    input_layout->addWidget(lbl_rating);
    input_layout->addWidget(rating_input_, 1);
    input_layout->addWidget(add_btn, 1);

    main_layout->addWidget(input_group);

    // --- Grupo: Ações ---
    auto* action_group = new QGroupBox("Ações de Gerenciamento", this);
    auto* action_layout = new QHBoxLayout(action_group);
    action_layout->setContentsMargins(10, 15, 10, 10);
    action_layout->setSpacing(8);

    auto* remove_btn = new QPushButton("Remover Selecionado", this);
    remove_btn->setObjectName("remove_btn");
    connect(remove_btn, &QPushButton::clicked, this, &main_window::on_remove_movie);
    action_layout->addWidget(remove_btn);

    auto* revenue_btn = new QPushButton("Calcular Receita Total", this);
    connect(revenue_btn, &QPushButton::clicked, this, &main_window::on_calculate_revenue);
    action_layout->addWidget(revenue_btn);

    auto* save_btn = new QPushButton("Salvar JSON", this);
    connect(save_btn, &QPushButton::clicked, this, &main_window::on_save);
    action_layout->addWidget(save_btn);

    auto* load_btn = new QPushButton("Carregar JSON", this);
    connect(load_btn, &QPushButton::clicked, this, &main_window::on_load);
    action_layout->addWidget(load_btn);

    main_layout->addWidget(action_group);

    // --- Barra de status ---
    status_label_ = new QLabel("Pronto.", this);
    status_label_->setObjectName("status_label");
    main_layout->addWidget(status_label_);

    // Carrega dados iniciais se houver
    refresh_table();
}

void main_window::on_add_movie() {
    // A GUI e uma camada fina: nao valida regras, apenas delega para o app
    try {
        Movie movie(
            title_input_->text().toStdString(),
            duration_input_->value(),
            rating_input_->value()
        );
        app_.add_movie(movie);
        title_input_->clear();
        refresh_table();
        status_label_->setText("Filme adicionado com sucesso.");
    } catch (const showtime_error& e) {
        // Excecao do dominio capturada pela base (Q2)
        QMessageBox::warning(this, "Erro de Validação", QString::fromStdString(e.what()));
    }
}

void main_window::on_remove_movie() {
    int row = table_->currentRow();
    if (row < 0) {
        status_label_->setText("Selecione um filme na tabela para remover.");
        return;
    }
    app_.remove_movie(static_cast<std::size_t>(row));
    refresh_table();
    status_label_->setText("Filme removido do catálogo.");
}

void main_window::on_calculate_revenue() {
    double total = app_.calculate_total_revenue();
    status_label_->setText(QString("Receita total do catálogo: R$ %1").arg(total, 0, 'f', 2));
}

void main_window::on_save() {
    // Delega para o app que usa o repository injetado (Q4-C)
    try {
        app_.save();
        status_label_->setText("Estado do cinema salvo em JSON com sucesso.");
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Erro ao Salvar", QString::fromStdString(e.what()));
    }
}

void main_window::on_load() {
    // Delega para o app que usa o repository injetado (Q4-C)
    try {
        app_.load();
        refresh_table();
        status_label_->setText(QString("Estado carregado: %1 filmes no catálogo.").arg(app_.movies().size()));
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Erro ao Carregar", QString::fromStdString(e.what()));
    }
}

void main_window::refresh_table() {
    const auto& movies = app_.movies();
    table_->setRowCount(static_cast<int>(movies.size()));

    for (int i = 0; i < static_cast<int>(movies.size()); ++i) {
        const auto& m = movies[static_cast<std::size_t>(i)];
        table_->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(m.get_title())));
        table_->setItem(i, 1, new QTableWidgetItem(QString::number(m.get_duration_minutes())));
        table_->setItem(i, 2, new QTableWidgetItem(QString::number(m.get_rating_age())));
        table_->setItem(i, 3, new QTableWidgetItem(QString::number(m.calculate_base_price(), 'f', 2)));
    }
}
