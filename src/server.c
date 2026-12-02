#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>      
#include <sys/socket.h>  
#include <netinet/in.h>  
#include "game.h"
#define PORT 8080
#define BOARD_SIZE 3

int main(){
    int server_fd;
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(server_fd == -1){
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
    else{
        printf("Socket created successfully\n");
    }
    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    int bind_result = bind(server_fd, (struct sockaddr *)&address, sizeof(address));
    if(bind_result < 0){
        perror("bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    else{
        printf("Bind successful at port %d\n", PORT);
    }

    int listen_result = listen(server_fd, 3);
    if(listen_result < 0){
        perror("listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    else{
        printf("Listening for connections on port %d\n", PORT);
    }

    socklen_t addrlen = sizeof(address);
    int player1_socket = accept(server_fd, (struct sockaddr *)&address, &addrlen);
    if(player1_socket < 0){
        perror("accept failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    else{
        printf("player1 connected successfully\n");
    }

        addrlen = sizeof(address);
        int player2_socket = accept(server_fd, (struct sockaddr *)&address, &addrlen);
    if(player2_socket < 0){
        perror("accept failed");
        close(player1_socket);
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    else{
        printf("player2 connected successfully\n");
    }

    const char *msg1 = "ASSIGN X\n";
    send(player1_socket, msg1, strlen(msg1), 0);
    const char *msg2 = "ASSIGN O\n";
    send(player2_socket, msg2, strlen(msg2), 0);

    char board[BOARD_SIZE][BOARD_SIZE];
    init_board(board);  

    GameStatus status = GAME_IN_PROGRESS;
    char current_turn = 'X';

    while(status == GAME_IN_PROGRESS)
    {
        if(current_turn == 'X')
        {
            char buffer[5];
            ssize_t bytes_received = recv(player1_socket, buffer, sizeof(buffer) - 1, 0);
            buffer[bytes_received] = '\0';
            if(make_move(board,buffer[0]-48,buffer[2]-48,current_turn) == 0)
            {
                const char *err = "Coordonate gresite, incercati din nou\n";
                send(player1_socket, err, strlen(err), 0);
                continue;
            }
        }
        else if(current_turn == 'O'){
            char buffer[5];
            ssize_t bytes_received = recv(player2_socket, buffer, sizeof(buffer) - 1, 0);
            buffer[bytes_received] = '\0';
            if(make_move(board,buffer[0]-48,buffer[2]-48,current_turn)==0)
                {
                    const char *err = "Coordonate gresite, incercati din nou\n";
                    send(player2_socket, err, strlen(err), 0);
                    continue;
                }
        }
        else{
            printf("caracter gresit\n");
        }
        if(check_winner(board) == 'X')
        {
            const char *win = "Ai castigat!\n";
            send(player1_socket, win, strlen(win), 0);
            const char *lose = "Ai pierdut=(!\n";
            send(player2_socket, lose, strlen(lose), 0);
            printf("castigatior %c\n",current_turn);
            status = GAME_FINISHED;
        }
         else if(check_winner(board) == 'O')
        {
            const char *win = "Ai castigat!\n";
            send(player2_socket, win, strlen(win), 0);
            const char *lose = "Ai pierdut=(!\n";
            send(player1_socket, lose, strlen(lose), 0);
            printf("castigatior %c\n",current_turn);
            status = GAME_FINISHED;
        }
        if(is_draw(board) == 1)
        {   
            const char *draw = "Egalitate!\n";
            send(player1_socket, draw, strlen(draw), 0);
            send(player2_socket, draw, strlen(draw), 0);
            printf("draw\n");
            status = GAME_FINISHED;
        }
        if(current_turn == 'O')
        {
            current_turn = 'X';
        }
        else{
            current_turn = 'O';
        }



    }


    close(player1_socket);
    close(player2_socket);
    close(server_fd);
    return 0;
}