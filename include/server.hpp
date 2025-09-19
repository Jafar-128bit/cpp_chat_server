#pragma once
#include <boost/asio.hpp>
#include <string>

class HttpServer {
public:
    HttpServer(boost::asio::io_context& io_context, unsigned short port);

    void start();

private:
    void do_accept();
    void handle_request(boost::asio::ip::tcp::socket socket);

    boost::asio::ip::tcp::acceptor acceptor_;
};
