#pragma once
#include "../httplib.h"

namespace audioled::net {

    struct HttpRequest {
        std::string body{};
    };

    struct HttpResponse {
        std::string body{};
        std::string contentType{"application/json"};
        std::uint16_t status{200};
    };

    enum class HttpMethod {
        Get, Post, Put, Delete
    };

    using RequestHandler = std::function<HttpResponse(const HttpRequest&)>;

    class HttpServer {
    public:
        void Start(std::string_view host, std::uint16_t port, std::string_view staticFilesPath);
        void RegisterMethod(HttpMethod method, std::string_view path, RequestHandler handler);
    private:
        httplib::Server server{};
        std::thread thread{};

        static void RegisterMethodHelper(const RequestHandler& handler, const httplib::Request& req, httplib::Response& res);
        void Listen(std::string_view host, std::uint16_t port, std::string_view staticFilesPath);
    };
}
