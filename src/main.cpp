#include "Movie.hpp"
#include "Room.hpp"
#include "Schedule.hpp"
#include "Ticket.hpp"
#include <iostream>
#include <memory>
#include <sstream>
#include <vector>

int main() {
    std::cout << "--- ROTEIRO DE TESTES MANUAIS COMPLETOS ---\n\n";

    // ==========================================
    // TESTE 2: Construtores e Destrutores (Ordem Esperada)
    // TESTE 6: Agregação (Independência do Objeto Agregado)
    // ==========================================
    std::cout << "###########################################\n";
    std::cout << "[TESTE 2 & 6] Inicializando Objetos Externos (Agregados):\n";
    std::cout << "###########################################\n";
    // O objeto agregado (Movie) é criado FORA da classe principal (Schedule)
    std::shared_ptr<Movie> shared_movie = std::make_shared<Movie>("Interstellar", 169, 12);
    Room test_room(1, 10, 12);
    std::cout << "\n";


    // ==========================================
    // TESTE 3: Encapsulamento
    // ==========================================
    std::cout << "###########################################\n";
    std::cout << "[TESTE 3] Verificação de Encapsulamento:\n";
    std::cout << "###########################################\n";
    std::cout << "Nota: Para testar a restrição de acesso a membros privados,\n";
    std::cout << "descomente as linhas abaixo no código-fonte para ver o erro de compilação.\n";
    // shared_movie->title_ = "Outro Nome"; // ERRO: 'title_' is private
    // test_room.id_ = 5;                  // ERRO: 'id_' is private
    std::cout << "-> Atributos privados protegidos com sucesso (Acesso apenas via Getters).\n\n";


    // ==========================================
    // TESTE 4: Lógica dos Métodos (Casos Normais e Limites)
    // ==========================================
    std::cout << "###########################################\n";
    std::cout << "[TESTE 4] Validando Métodos com Caso Normal e Limite:\n";
    std::cout << "###########################################\n";
    
    // Classe Movie - Caso Normal
    std::cout << "Movie (Caso Normal - Interstellar): R$ " << shared_movie->calculate_base_price() << " (Esperado: 25.5)\n";
    // Classe Movie - Caso Limite (Valores zerados / vazios)
    Movie limit_movie("", 0, 0);
    std::cout << "Movie (Caso Limite - Vazio/Zero): R$ " << limit_movie.calculate_base_price() << " (Esperado: 20)\n\n";

    // Classe Room - Caso Normal
    std::cout << "Room (Caso Normal - Sala 10x12): " << test_room.calculate_total_capacity() << " assentos (Esperado: 120)\n";
    // Classe Room - Caso Limite (Sala sem tamanho)
    Room limit_room(99, 0, 0);
    std::cout << "Room (Caso Limite - Sala 0x0): " << limit_room.calculate_total_capacity() << " assentos (Esperado: 0)\n\n";

    // Classe Session - Caso Normal & Limite
    std::shared_ptr<Movie> short_movie = std::make_shared<Movie>("Curtas", 30, 0);
    Session test_session(short_movie, test_room, 600); // Sessão às 10:00 (600 min)
    
    std::cout << "Session (Caso Normal - Reservando assento 5,5): " 
              << (test_session.reserve_seat(5, 5) ? "Sucesso" : "Falha") << " (Esperado: Sucesso)\n";
    std::cout << "Session (Caso Limite - Reservando assento duplicado 5,5): " 
              << (test_session.reserve_seat(5, 5) ? "Sucesso" : "Falha") << " (Esperado: Falha)\n";
    std::cout << "Session (Caso Limite - Índice fora dos limites da matriz 99,99): " 
              << (test_session.reserve_seat(99, 99) ? "Sucesso" : "Falha") << " (Esperado: Falha - Sem travar)\n\n";


    // ==========================================
    // TESTE 5: Composição (Ciclo de Vida do Dono)
    // ==========================================
    std::cout << "###########################################\n";
    std::cout << "[TESTE 5] Iniciando Bloco Isolado para o Dono (Schedule):\n";
    std::cout << "###########################################\n";
    {
        // Instancia o objeto dono (Schedule) dentro do escopo local { }
        std::unique_ptr<Schedule> daily_schedule = std::make_unique<Schedule>();
        
        // Schedule - Caso Normal (Inserção bem-sucedida)
        std::cout << "Schedule (Caso Normal - Adicionando Sessão 14:00): " 
                  << (daily_schedule->create_and_add_session(shared_movie, test_room, 840) ? "Sucesso" : "Falha") << "\n";
        
        // Schedule - Caso Limite (Tentativa de colisão de horário na mesma sala)
        std::cout << "Schedule (Caso Limite - Forçando colisão às 15:00): " 
                  << (daily_schedule->create_and_add_session(shared_movie, test_room, 900) ? "Sucesso" : "Falha (Invariante Protegida)") << "\n";
        
        // Adicionando outra sessão válida mais tarde
        daily_schedule->create_and_add_session(shared_movie, test_room, 1100); // 18:20

        std::cout << "Total de sessões ativas no Cronograma dentro do bloco: " << daily_schedule->get_sessions_count() << "\n";
        std::cout << "Saindo do bloco agora (O Schedule será destruído e deve levar seus dependentes junto)...\n";
    } 
    // <- Esperado por RAII: As duas sessões compostas devem disparar os destrutores AQUI antes do print abaixo
    std::cout << "Fora do bloco com sucesso!\n\n";


    // ==========================================
    // Continuação do TESTE 6: Validação da Independência do Agregado
    // ==========================================
    std::cout << "###########################################\n";
    std::cout << "[TESTE 6 - Conclusão] Verificando Sobrevivência do Objeto Agregado:\n";
    std::cout << "###########################################\n";
    std::cout << "O cronograma acabou, mas o filme agregado original ainda existe na memória.\n";
    std::cout << "Título do filme sobrevivente: " << shared_movie->get_title() << "\n\n";

    // ==========================================
    // TP2: Heranca, Polimorfismo e Interface Pura
    // ==========================================
    std::cout << "###########################################\n";
    std::cout << "[TP2] Heranca com destrutor virtual:\n";
    std::cout << "###########################################\n";
    Ticket* base_ticket = new StandardTicket("Interstellar", 25.50, 12);
    delete base_ticket;
    std::cout << "\n";

    std::cout << "###########################################\n";
    std::cout << "[TP2] Polimorfismo dinamico com unique_ptr:\n";
    std::cout << "###########################################\n";
    {
        std::vector<std::unique_ptr<Ticket>> tickets;
        tickets.push_back(std::make_unique<StandardTicket>("Interstellar", 25.50, 12));
        tickets.push_back(std::make_unique<PremiumTicket>("Duna 2", 30.00, 12.00));

        for (const auto& ticket : tickets) {
            std::ostringstream description;
            ticket->describe(description);
            std::cout << description.str() << " | preco: R$ " << ticket->calculate_price() << "\n";
        }

        const Ticket* highest = highest_value_ticket(tickets);
        if (highest != nullptr) {
            std::cout << "Maior ingresso: " << highest->get_movie_title()
                      << " por R$ " << highest->calculate_price() << "\n";
        }

        const StandardTicket scannable_ticket("Matrix", 22.00, 14);
        std::cout << "Codigo lido pela interface Scannable: "
                  << read_scan_code(scannable_ticket) << "\n";
        std::cout << "Saindo do bloco de ingressos; unique_ptr deve destruir derivadas antes da base.\n";
    }
    std::cout << "\n";

    // Finalização do programa - Limpeza automática do escopo global
    std::cout << "===========================================\n";
    std::cout << "Encerrando a função main(). Objetos globais serão destruídos na ordem inversa:\n";
    std::cout << "===========================================\n";
    return 0;
}
