#include "WsClient.h"
#include <iostream>

bool WsClient::connect(const std::string& uri) {
    client_.clear_access_channels(websocketpp::log::alevel::all);
    client_.clear_error_channels(websocketpp::log::elevel::all);

    client_.init_asio();

    client_.set_message_handler([this](websocketpp::connection_hdl, client_t::message_ptr msg) {
        if (onMessage) onMessage(msg->get_payload());
    });

    websocketpp::lib::error_code ec;
    auto con = client_.get_connection(uri, ec);
    if (ec) {
        std::cerr << "Connect error: " << ec.message() << "\n";
        return false;
    }

    hdl_ = con->get_handle();
    client_.connect(con);

    th_ = std::thread([this]() { client_.run(); });
    connected_ = true;
    return true;
}

void WsClient::sendText(const std::string& text) {
    if (!connected_) return;
    websocketpp::lib::error_code ec;
    client_.send(hdl_, text, websocketpp::frame::opcode::text, ec);
}

void WsClient::close() {
    if (!connected_) return;
    websocketpp::lib::error_code ec;
    client_.close(hdl_, websocketpp::close::status::normal, "bye", ec);
    if (th_.joinable()) th_.join();
    connected_ = false;
}