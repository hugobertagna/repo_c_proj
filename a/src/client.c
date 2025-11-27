
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage : %s <socket_path>\n", argv[0]);
        return 1;
    }

    //Création du socket
    int sock = socket(AF_LOCAL, SOCK_STREAM, 0);

    //Définition de l'adresse du socket
    struct sockaddr_un addr = { .sun_family = AF_LOCAL };
    strncpy(addr.sun_path, argv[1], sizeof(addr.sun_path) - 1);

    //Connexion au serveur

    printf("Connexion au serveur...\n");
    if (connect(sock, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
        perror("connect");
        exit(1);
    }


    //Réception du message du serveur

    char buffer[256];
    //nettoyage du buffer
    memset(buffer, 0, sizeof(buffer));

    int n = recv(sock, buffer, sizeof(buffer) -1, 0);
    if (n > 0) {
        printf("Message du serveur : %s", buffer);
    } else {
        perror("recv");
    }

    // On ferme 
    close(sock);
    return 0;
}