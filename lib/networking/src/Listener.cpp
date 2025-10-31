#include "Listener.h"

#include <iostream>

#include "Session.h"

namespace networking {
ListenerError::ListenerError(const boost::system::error_code& ec, const std::string_view reason)
    : runtime_error(std::format("Listener Error. Code: {}, Reason: {}.", ec.what(), reason)) {}

ListenerError::ListenerError(const std::string& reason) : runtime_error(reason) {}

Listener::Listener(net::io_context& ioc, ip::tcp::endpoint endpoint) : ioc(ioc), acceptor(ioc) {
    boost::system::error_code ec;
    acceptor.open(endpoint.protocol(), ec);
    if (ec) {
        throw ListenerError(ec, "opening acceptor");
    }

    acceptor.set_option(net::socket_base::reuse_address(true), ec);
    if (ec) {
        throw ListenerError(ec, "setting option to reuse address");
    }

    acceptor.bind(endpoint, ec);
    if (ec) {
        throw ListenerError(ec, "binding to endpoint");
    }

    acceptor.listen(net::socket_base::max_listen_connections, ec);
    if (ec) {
        throw ListenerError(ec, "start listening");
    }
}

void Listener::start() {
    if (not acceptor.is_open()) {
        throw ListenerError("acceptor is not open");
    }

    doAccept();
}

void Listener::doAccept() {
    acceptor.async_accept(net::make_strand(ioc),
                          beast::bind_front_handler(&Listener::onAccept, shared_from_this()));
}

void Listener::onAccept(boost::system::error_code ec, ip::tcp::socket socket) {
    if (ec) {
        throw ListenerError(ec, "on accept");
    }
    std::make_shared<Session>(std::move(socket))->start();

    doAccept();
}
}  // namespace networking