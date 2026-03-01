#pragma once

#define ASIO_STANDALONE
#include <websocketpp/config/asio_no_tls.hpp>
#include <websocketpp/server.hpp>

#include <set>
#include <mutex>
#include <string>
#include <functional>

class WsServer {
public:
    using server_t = websocketpp::server<websocketpp::config::asio>;

    void run(uint16_t port);

    // Callbacks to integrate with your app:
    std::function<void(const std::string& msg)> onMessage;

    // Broadcast to all connected clients:
    void broadcast(const std::string& msg);

private:
    void on_open(websocketpp::connection_hdl hdl);
    void on_close(websocketpp::connection_hdl hdl);
    void on_message(websocketpp::connection_hdl hdl, server_t::message_ptr msg);

private:
    server_t server_;
    std::set<websocketpp::connection_hdl, std::owner_less<websocketpp::connection_hdl>> conns_;
    std::mutex conns_mtx_;
};