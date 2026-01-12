// TicTacToeClient.cpp : Bu dosya 'main' işlevi içeriyor. Program yürütme orada başlayıp biter.
//

#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in serv_addr;

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        std::cout << "Connection Failed! Ensure Server is running.\n";
        return -1;
    }

    std::cout << "Connected to server. Waiting for game to start...\n";

    char buffer[1024] = { 0 };
    while (true) {
        memset(buffer, 0, 1024);
        int valread = recv(sock, buffer, 1024, 0);

        if (valread <= 0) {
            std::cout << "Server disconnected.\n";
            break;
        }

        std::string msg(buffer);

        
        if (msg.find("VICTORY") != std::string::npos) {
            std::cout << "\n*** VICTORY! ***\n";
            std::cout << "Game restarting...\n";
            continue;
        }
        else if (msg.find("DEFEAT") != std::string::npos) {
            std::cout << "\n--- DEFEAT --- \n";
            std::cout << "Game restarting...\n";
            continue;
        }
        else if (msg.find("DRAW") != std::string::npos) {
            std::cout << "\n=== DRAW ===\n";
            std::cout << "Game restarting...\n";
            continue;
        }

        
        std::cout << msg;

        
        if (msg.find("Your Turn") != std::string::npos) {
            std::string move;
            std::cout << "Enter move (1-9): ";
            std::getline(std::cin, move);
            send(sock, move.c_str(), (int)move.length(), 0);
        }
    }

    closesocket(sock);
    WSACleanup();
    system("pause");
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
