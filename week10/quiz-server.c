#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080

int main() {
    int server_fd, client_sock;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    char *questions[] = {
        "What is 2 + 2?",
        "Capital of Pakistan?",
        "Color of the sky?",
        "How many days in a week?"
    };

    char *answers[] = {
        "4",
        "Islamabad",
        "blue",
        "7"
    };

    srand(time(NULL));
    int q = rand() % 4;  // pick random question

    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    bind(server_fd, (struct sockaddr *)&address, sizeof(address));
    listen(server_fd, 3);

    printf("Quiz Server running... waiting for client.\n");

    client_sock = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen);

    // Send random question
    send(client_sock, questions[q], strlen(questions[q]), 0);

    // Receive answer
    char buffer[100] = {0};
    read(client_sock, buffer, sizeof(buffer));

    // Check answer
    if (strcasecmp(buffer, answers[q]) == 0)
        send(client_sock, "Correct!\n", 12, 0);
    else
        send(client_sock, "Wrong!\n", 10, 0);

    close(client_sock);
    printf("Client disconnected. Server closed.\n");
    return 0;
}
