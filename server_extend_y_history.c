#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h> 
#include <sys/socket.h>
#include <netinet/in.h>

#define MAX_HISTORY 100  // Maximum number of commands to store

void error(const char *msg)
{
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, portno;
    socklen_t clilen;
    char buffer[256];
    struct sockaddr_in serv_addr, cli_addr;
    int n;
    
    // To store the history of commands
    char *history[MAX_HISTORY];  // Array of strings to store commands
    int command_count = 0;       // Keeps track of the number of commands

    if (argc < 2) {
        fprintf(stderr, "ERROR, no port provided\n");
        exit(1);
    }
    
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) 
        error("ERROR opening socket");
    
    bzero((char *) &serv_addr, sizeof(serv_addr));
    portno = atoi(argv[1]);
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);
    
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) 
        error("ERROR on binding");
    
    listen(sockfd, 5);
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (newsockfd < 0) 
        error("ERROR on accept");

    while (1) {
        bzero(buffer, 256);
        n = read(newsockfd, buffer, 255);
        if (n < 0) error("ERROR reading from socket");
        
        // If the client sends 'exit', break out of the loop and print history
        if (strncmp("exit", buffer, 4) == 0) {
            printf("Server exiting...\n");
            break;
        }

        // Store the command in history
        if (command_count < MAX_HISTORY) {
            history[command_count] = strdup(buffer);  // Dynamically allocate and copy the command
            command_count++;
        }

        printf("Command received: %s\n", buffer);

        // Execute the command and capture the output
        FILE *fp;
        char result[1024] = {0};
        fp = popen(buffer, "r");
        if (fp == NULL) {
            strcpy(result, "Error executing command.\n");
        } else {
            fread(result, sizeof(char), 1024, fp);
            pclose(fp);
        }

        // Send the result back to the client
        n = write(newsockfd, result, strlen(result));
        if (n < 0) error("ERROR writing to socket");
    }

    int i;
    // Print the command history after the server exits
    printf("Command Execution History:\n");
    for ( i = 0; i < command_count; i++) {
        printf("%d: %s", i + 1, history[i]);  // Print each stored command
        free(history[i]);  // Free the dynamically allocated memory
    }

    close(newsockfd);
    close(sockfd);
    return 0;
}
