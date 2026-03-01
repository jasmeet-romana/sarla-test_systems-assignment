#include "WsServer.h"
#include <iostream>

void WsServer::on_open(websocketpp::connection_hdl hdl) {
    std::lock_guard<std::mutex> lk(conns_mtx_);
    conns_.insert(hdl);
}

void WsServer::on_close(websocketpp::connection_hdl hdl) {
    std::lock_guard<std::mutex> lk(conns_mtx_);
    conns_.erase(hdl);
}

void WsServer::on_message(websocketpp::connection_hdl, server_t::message_ptr msg) {
    if (onMessage) onMessage(msg->get_payload());
}

void WsServer::broadcast(const std::string& msg) {
    std::lock_guard<std::mutex> lk(conns_mtx_);
    for (auto& hdl : conns_) {
        websocketpp::lib::error_code ec;
        server_.send(hdl, msg, websocketpp::frame::opcode::text, ec);
        // ignore send errors (client might have disconnected)
    }
}

void WsServer::run(uint16_t port) {
    server_.clear_access_channels(websocketpp::log::alevel::all);
    server_.clear_error_channels(websocketpp::log::elevel::all);

    server_.init_asio();
    server_.set_open_handler([this](websocketpp::connection_hdl hdl){ on_open(hdl); });
    server_.set_close_handler([this](websocketpp::connection_hdl hdl){ on_close(hdl); });
    server_.set_message_handler([this](websocketpp::connection_hdl hdl, server_t::message_ptr msg){
        on_message(hdl, msg);
    });

    server_.listen(port);
    server_.start_accept();

    std::cout << "[Server] Listening on ws://localhost:" << port << "\n";
    server_.run();
}