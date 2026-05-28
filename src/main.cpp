#include "Movie.hpp"
#include "Room.hpp"
#include "Schedule.hpp"
#include <iostream>
#include <memory>

int main() {
    std::cout << "--- ROTEIRO DE TESTES MANUAIS ---\n\n";

    // ==========================================
    // TESTE 6: Agregação (independência)
    // O objeto agregado (movie) é criado FORA da classe principal
    // ==========================================
    std::cout << "[TESTE 6] Criando objeto agregado fora:\n";
    std::shared_ptr<Movie> shared_movie = std::make_shared<Movie>("Interstellar", 169, 12);
    Room test_room(1, 10, 12);
    std::cout << "\n";

    // ==========================================
    // TESTE 4: Lógica dos métodos (Casos Limite e Normais)
    // ==========================================
    std::cout << "[TESTE 4] Validando metodos com caso normal e limite:\n";
    // Caso normal
    std::cout << "Preco normal calculado (Interstellar): R$ " << shared_movie->calculate_base_price() << "\n";
    // Caso limite (Filme vazio/sem duracao nao quebra o calculo)
    Movie limit_movie("", 0, 0);
    std::cout << "Preco caso limite calculado (Vazio): R$ " << limit_movie.calculate_base_price() << "\n\n";

    // ==========================================
    // TESTE 5: Composição (ciclo de vida)
    // Criando o objeto dono dentro de um bloco isolado { }
    // ==========================================
    std::cout << "[TESTE 5] Iniciando bloco isolado para o Dono (Schedule):\n";
    {
        std::unique_ptr<Schedule> daily_schedule = std::make_unique<Schedule>();
        daily_schedule->create_and_add_session(shared_movie, test_room, 840);
        daily_schedule->create_and_add_session(shared_movie, test_room, 1100);

        std::cout << "Sessoes ativas dentro do bloco: " << daily_schedule->get_sessions_count() << "\n";
        std::cout << "Saindo do bloco agora...\n";
    } 
    // <- Esperado: mensagens de destruicao das sessoes compostas ANTES de chegar na linha de baixo
    std::cout << "Fora do bloco!\n\n";

    // ==========================================
    // Continuação do TESTE 6
    // Confirmando que o objeto agregado sobreviveu à destruição do dono
    // ==========================================
    std::cout << "[TESTE 6 - Continuação] Verificando se o agregado ainda existe:\n";
    std::cout << "Filme agregado sobrevivente: " << shared_movie->get_title() << "\n\n";

    std::cout << "Encerrando main(). O filme do escopo externo será destruído agora:\n";
    return 0;
}
