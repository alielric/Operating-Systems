// TicTacToeServer.cpp : Bu dosya 'main' işlevi içeriyor. Program yürütme orada başlayıp biter.
//


#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <string>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

std::mutex print_mutex;
std::mutex queue_mutex;
std::vector<SOCKET> client_queue;

void safe_print(const std::string& message) {
    std::lock_guard<std::mutex> lock(print_mutex);
    std::cout << "[SERVER LOG]: " << message << std::endl;
}

void game_session(SOCKET player1, SOCKET player2, int game_id) {
    safe_print("Game room " + std::to_string(game_id) + " created.");

    auto send_msg = [](SOCKET s, std::string m) {
        send(s, m.c_str(), (int)m.length(), 0);
        };

    send_msg(player1, "START X\n");
    send_msg(player2, "START O\n");

    SOCKET current_socket = player1;
    SOCKET other_socket = player2;
    char current_symbol = 'X';

    bool players_connected = true;

    
    while (players_connected) {

        char board[3][3] = { {'1','2','3'}, {'4','5','6'}, {'7','8','9'} };
        int moves = 0;
        bool game_over = false;

        safe_print("Game Room " + std::to_string(game_id) + ": New game starting");

        while (!game_over && moves < 9) {

            std::string board_str = "\nCurrent Board:\n";
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    board_str += board[i][j];
                    board_str += " ";
                }
                board_str += "\n";
            }
            send_msg(player1, board_str);
            send_msg(player2, board_str);

            send_msg(current_socket, "Your Turn\n");
            send_msg(other_socket, "Opponent's Turn - Please Wait...\n");

            char buffer[1024] = { 0 };
            int valread = recv(current_socket, buffer, 1024, 0);

            if (valread <= 0) {
                players_connected = false;
                break;
            }

            int choice = buffer[0] - '1';
            int row = choice / 3;
            int col = choice % 3;

            if (choice >= 0 && choice < 9 && board[row][col] != 'X' && board[row][col] != 'O') {
                board[row][col] = current_symbol;
                moves++;

                bool win = false;
                if (board[row][0] == board[row][1] && board[row][1] == board[row][2]) win = true;
                if (board[0][col] == board[1][col] && board[1][col] == board[2][col]) win = true;
                if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) win = true;
                if (board[0][2] == board[1][1] && board[2][0] == board[1][1]) win = true;

                if (win) {
                    
                    send_msg(current_socket, "VICTORY! You Won!\n");
                    send_msg(other_socket, "DEFEAT! You Lost.\n");

                    game_over = true;
                    players_connected = false; 
                }
                else if (moves == 9) {
                    
                    send_msg(player1, "GAME DRAW!\n");
                    send_msg(player2, "GAME DRAW!\n");

                    game_over = true;
                    
                }
                else {
                    SOCKET temp = current_socket;
                    current_socket = other_socket;
                    other_socket = temp;
                    current_symbol = (current_symbol == 'X') ? 'O' : 'X';
                }
            }
        }

        
        if (players_connected) {
            safe_print("Draw! Restarting game session...");
            Sleep(2000);
        }
    }

    safe_print("Game room " + std::to_string(game_id) + " closed.");
    closesocket(player1);
    closesocket(player2);
}

int main() {
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);

    SOCKET server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8080);

    bind(server_fd, (struct sockaddr*)&address, sizeof(address));
    listen(server_fd, 3);

    safe_print("Server is ready. Waiting for players...");
    int game_id_counter = 1;

    while (true) {
        new_socket = accept(server_fd, (struct sockaddr*)&address, &addrlen);
        if (new_socket == INVALID_SOCKET) continue;

        safe_print("Player connected.");

        queue_mutex.lock();
        client_queue.push_back(new_socket);
        int q_size = client_queue.size();
        queue_mutex.unlock();

        if (q_size >= 2) {
            queue_mutex.lock();
            SOCKET p1 = client_queue[0];
            SOCKET p2 = client_queue[1];
            client_queue.erase(client_queue.begin(), client_queue.begin() + 2);
            queue_mutex.unlock();

            std::thread t(game_session, p1, p2, game_id_counter++);
            t.detach();
        }
        else {
            const char* msg = "Waiting for an opponent...\n";
            send(new_socket, msg, strlen(msg), 0);
        }
    }
    return 0;
}

// Programı çalıştır: Ctrl + F5 veya Hata Ayıkla > Hata Ayıklamadan Başlat menüsü
// Programda hata ayıkla: F5 veya Hata Ayıkla > Hata Ayıklamayı Başlat menüsü

// Kullanmaya Başlama İpuçları: 
//   1. Dosyaları eklemek/yönetmek için Çözüm Gezgini penceresini kullanın
//   2. Kaynak denetimine bağlanmak için Takım Gezgini penceresini kullanın
//   3. Derleme çıktısını ve diğer iletileri görmek için Çıktı penceresini kullanın
//   4. Hataları görüntülemek için Hata Listesi penceresini kullanın
//   5. Yeni kod dosyaları oluşturmak için Projeye Git > Yeni Öğe ekle veya varolan kod dosyalarını projeye eklemek için Proje > Var Olan Öğeyi Ekle adımlarını izleyin
//   6. Bu projeyi daha sonra yeniden açmak için Dosya > Aç > Proje'ye gidip .sln uzantılı dosyayı seçin
