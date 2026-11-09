#include "MultiplexingServer.h"

// Function signature for the program to accept command-line arguments
// argc: Argument count (Represents the number of arguments passed to the program)
// argv: Argument vector (Array of null-terminated chars containing the arguments)
int main(int argc, char** argv)
{
    // Get the port number
    int Port = PORT_NUMBER;

    if (argc == 2)
    {
        Port = atoi(argv[1]);
    }

    printf("Using port number : [%d]\n", Port);

    // Start and run the server
    MultiplexingServer* server = &MultiplexingServer::GetInstance();

    if (server->Init(Port))
    {
        server->Run();
    }

    // Exit the server
    server->Exit();

    return 0;
}
