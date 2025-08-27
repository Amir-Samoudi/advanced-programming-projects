#include "IOHandler.hpp"

int main(int argc, char *argv[])
{
    IOHandler io_handler(argc, argv);
    io_handler.run();

    return 0;
}