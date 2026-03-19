#include "client.h"

int main(int argc, char* argv[])
{
    Client client(argv[1]);
    
    client.run();
    
    return 0;
}