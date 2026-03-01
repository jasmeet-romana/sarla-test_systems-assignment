#pragma once

#define ASIO_STANDALONE
#include <websocketpp/config/asio_no_tls_client.hpp>
#include <websocketpp/client.hpp>

#include <string>
#include <functional>
#include <thread>

class WsClient {
public:
    using client_t = websocketpp::client<websocketpp::config::asio_client>;

    bool connect(const std::string& uri);
    void sendText(const std::string& text);
    void close();

    std::function<void(const std::string&)> onMessage;

private:
    void runThread();

private:
    client_t client_;
    websocketpp::connection_hdl hdl_;
    websocketpp::lib::error_code ec_;
    std::thread th_;
    bool connected_{false};
};