#include "server.hpp"
#include <iostream>
#include <memory>

using boost::asio::ip::tcp;

HttpServer::HttpServer(boost::asio::io_context& io_context, unsigned short port)
    : acceptor_(io_context, tcp::endpoint(tcp::v4(), port)) {}

void HttpServer::start() {
    do_accept();
}

void HttpServer::do_accept() {
    acceptor_.async_accept(
        [this](boost::system::error_code ec, tcp::socket socket) {
            if (!ec) {
                handle_request(std::move(socket));
            }
            do_accept();
        }
    );
}

void HttpServer::handle_request(tcp::socket socket) {
    auto buffer = std::make_shared<boost::asio::streambuf>();
    auto shared_socket = std::make_shared<tcp::socket>(std::move(socket));

    boost::asio::async_read_until(*shared_socket, *buffer, "\r\n\r\n",
        [buffer, shared_socket](boost::system::error_code ec, std::size_t) {
            if (!ec) {
                std::istream stream(buffer.get());
                std::string request_line;
                std::getline(stream, request_line);

                // Remove trailing \r
                if (!request_line.empty() && request_line.back() == '\r')
                    request_line.pop_back();

                std::cout << "Received request: " << request_line << std::endl;

                // ----------------- ADD YOUR ROUTING LOGIC HERE -----------------
                // Example basic routing:
                std::string response_body = "Hello, world!";
                if (request_line.rfind("GET /hello", 0) == 0) {
                    response_body = "Hello endpoint!";
                } else if (request_line.rfind("POST", 0) == 0) {
                    response_body = "Received a POST!";
                }

                // Build HTTP response
                std::string response =
                    "HTTP/1.1 200 OK\r\n"
                    "Content-Type: text/plain\r\n"
                    "Content-Length: " + std::to_string(response_body.size()) + "\r\n"
                    "Connection: close\r\n"
                    "\r\n" +
                    response_body;

                boost::asio::async_write(*shared_socket, boost::asio::buffer(response),
                    [shared_socket](boost::system::error_code ec, std::size_t) {
                        if (ec) {
                            std::cerr << "Write error: " << ec.message() << std::endl;
                        }
                        // Socket will be closed automatically when shared_ptr goes out of scope
                    }
                );
            } else {
                std::cerr << "Read error: " << ec.message() << std::endl;
            }
        }
    );
}
