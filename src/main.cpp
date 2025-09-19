#include "server.hpp"
#include <boost/asio.hpp>
#include <iostream>

int main() {
    try {
        boost::asio::io_context io_context;
        HttpServer server(io_context, 8080);
        std::cout << "Server running on http://localhost:8080" << std::endl;
        server.start();
        io_context.run();
    } catch (std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
}
