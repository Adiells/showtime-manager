#include "app.hpp"
#include "json_repository.hpp"
#include "main_window.hpp"

#include <QApplication>

// Ponto de entrada da interface grafica (Q6).
// A GUI e uma camada fina sobre a logica de dominio existente.
// Nenhuma regra de negocio e definida aqui.
int main(int argc, char** argv) {
    QApplication qt_app(argc, argv);

    // Cria o repositorio de producao (JSON no disco) e injeta no app (DIP - Q4)
    json_repository repo("estado_cinema.json");
    showtime_app core(repo);

    // Cria a janela principal passando a referencia do app
    main_window window(core);
    window.show();

    return qt_app.exec();
}
